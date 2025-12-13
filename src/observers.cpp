#include "observers.hpp"

#include <iostream>


std::mutex cout_mutex;

void ConsoleObserver::on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool res) {
    std::lock_guard<std::mutex> lg(cout_mutex);
    std::cout << "Fighting: ";
    attacker->print();
    std::cout << (res ? " wins " : " loses ");
    defender->print();
    std::cout << std::endl;
}

FileObserver::FileObserver() { file.open("log.txt", std::ios::app); }

FileObserver::~FileObserver() {
    if (file.is_open()) {
        file.close();
    }
}

void FileObserver::on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool res) {
    std::lock_guard<std::mutex> lg(file_mutex);
    if (!file.is_open()) {
        throw std::runtime_error("File is not open");
    }
    file << "Fighting: Attacker - " << attacker->name << " on (" << attacker->x << ", " << attacker->y << ")";
    file << (res ? " wins " : " loses ");
    file << "Defender - " << defender->name << " on (" << defender->x << ", " << defender->y << ")\n";
    file.flush();
}

void FileObserver::log_movement(const std::shared_ptr<NPC> npc, int old_x, int old_y) {
    std::lock_guard<std::mutex> lg(file_mutex);
    if (!file.is_open()) {
        throw std::runtime_error("File is not open");
    }
    file << "Movement: " << npc->name << " from (" << old_x << ", " << old_y << ") to (" << npc->x << ", " << npc->y << ")\n";
    file.flush();
}

void DeathObserver::on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool res) {
    if (res) {
        dead_npcs.insert(defender);
    }
}

void DeathObserver::clear() { dead_npcs.clear(); }