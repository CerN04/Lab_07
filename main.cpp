#include <atomic>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>
#include <string>
#include <thread>

#include "Bandit.hpp"
#include "battlefield.hpp"
#include "Elf.hpp"
#include "factory.hpp"
#include "NPC.hpp"
#include "observers.hpp"
#include "Squirrel.hpp"


std::ostream &operator<<(std::ostream &os, const NPCSet &array) {
    for (auto &n : array) {
        os << *n << std::endl;
    }
    return os;
}

int main() {
    Battlefield battlefield;
    auto console_obs = std::make_shared<ConsoleObserver>();
    auto file_obs = std::make_shared<FileObserver>();
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    std::cout << "Generating ..." << std::endl;
    for (size_t i = 0; i < 50; ++i) {
        std::string types[] = {"Squirrel", "Elf", "Bandit"};
        std::string type = types[std::rand() % 3];
        int x = std::rand() % battlefield.MAP_SIZE;
        int y = std::rand() % battlefield.MAP_SIZE;
        auto npc = NPCFactory::createNPC(type, x, y);
        if (npc) {
            npc->subscribe(console_obs);
            npc->subscribe(file_obs);
            battlefield.add_npc(npc);
        }
    }
    std::atomic<bool> running = true;
    std::thread move_thread([&battlefield, &running, &file_obs] {
        std::random_device rd;
        std::mt19937 gen(rd());
        while (running.load()) {
            {
                std::unique_lock<std::shared_mutex> lk(battlefield.bf_mutex);
                for (const auto &npc : battlefield.nps_spis) {
                    if (!npc->alive)
                        continue;
                    int old_x = npc->x;
                    int old_y = npc->y;
                    int md = npc->move_dist();
                    std::uniform_int_distribution<int> dis(-md, md);
                    int dx = 0, dy = 0;
                    int attempts = 0;
                    do {
                        dx = dis(gen);
                        dy = dis(gen);
                        ++attempts;
                    } while (dx * dx + dy * dy > md * md && attempts < 10);
                    int nx = std::max(0, std::min(battlefield.MAP_SIZE - 1, npc->x + dx));
                    int ny = std::max(0, std::min(battlefield.MAP_SIZE - 1, npc->y + dy));
                    npc->x = nx;
                    npc->y = ny;
                    if (old_x != npc->x || old_y != npc->y) {
                        file_obs->log_movement(npc, old_x, old_y);
                    }
                }
                std::vector<std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>>> to_fight;
                for (auto it1 = battlefield.nps_spis.begin(); it1 != battlefield.nps_spis.end(); ++it1) {
                    auto npc1 = *it1;
                    if (!npc1->alive)
                        continue;
                    for (auto it2 = std::next(it1); it2 != battlefield.nps_spis.end(); ++it2) {
                        auto npc2 = *it2;
                        if (!npc2->alive)
                            continue;
                        if (npc1->is_murder_range(npc2, npc1->kill_dist())) {
                            to_fight.emplace_back(npc1, npc2);
                        }
                        if (npc2->is_murder_range(npc1, npc2->kill_dist())) {
                            to_fight.emplace_back(npc2, npc1);
                        }
                    }
                }
                lk.unlock();
                if (!to_fight.empty()) {
                    std::lock_guard<std::mutex> ql(battlefield.queue_mutex);
                    for (auto &pr : to_fight) {
                        battlefield.fight_queue.push(pr);
                    }
                    battlefield.queue_cv.notify_one();
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
    });
    std::thread fight_thread([&battlefield, &running] {
        while (running.load()) {
            std::unique_lock<std::mutex> ul(battlefield.queue_mutex);
            battlefield.queue_cv.wait(ul, [&] { return !battlefield.fight_queue.empty() || !running.load(); });
            if (!running.load())
                break;
            auto p = battlefield.fight_queue.front();
            battlefield.fight_queue.pop();
            ul.unlock();
            std::unique_lock<std::shared_mutex> bl(battlefield.bf_mutex);
            if (!p.first->alive || !p.second->alive)
                continue;
            p.first->accept(battlefield.visitor, p.second);
        }
    });
    std::cout << "Fighting ..." << std::endl << "Initial NPCs: " << battlefield.nps_spis.size() << std::endl;
    for (int sec = 0; sec < 30; ++sec) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        {
            std::shared_lock<std::shared_mutex> sl(battlefield.bf_mutex);
            std::lock_guard<std::mutex> cl(cout_mutex);
            std::cout << "Map at second " << sec + 1 << ":" << std::endl;
            std::vector<std::vector<char>> grid(battlefield.MAP_SIZE, std::vector<char>(battlefield.MAP_SIZE, '.'));
            for (const auto &npc : battlefield.nps_spis) {
                if (!npc->alive)
                    continue;
                char sym = ' ';
                if (npc->is_Squirrel())
                    sym = 'S';
                else if (npc->is_Elf())
                    sym = 'E';
                else if (npc->is_Bandit())
                    sym = 'B';
                grid[npc->y][npc->x] = sym;
            }
            for (const auto &row : grid) {
                for (char c : row) {
                    std::cout << c;
                }
                std::cout << std::endl;
            }
        }
    }
    running = false;
    battlefield.queue_cv.notify_all();
    move_thread.join();
    fight_thread.join();
    std::cout << "\nSurvivors:" << std::endl;
    {
        std::shared_lock<std::shared_mutex> sl(battlefield.bf_mutex);
        for (const auto &npc : battlefield.nps_spis) {
            if (npc->alive) {
                std::lock_guard<std::mutex> cl(cout_mutex);
                std::cout << *npc << std::endl;
            }
        }
    }
    return 0;
}