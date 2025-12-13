#pragma once

#include <fstream>
#include <memory>
#include <mutex>
#include <set>

#include "NPC.hpp"


extern std::mutex cout_mutex;

struct ConsoleObserver : public IFightObserver {
    void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool res) override;
};

struct FileObserver : public IFightObserver {
    std::ofstream file;
    std::mutex file_mutex;
    FileObserver();
    FileObserver(const FileObserver &) = delete;
    FileObserver &operator=(const FileObserver &) = delete;
    ~FileObserver();
    void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool res) override;
    void log_movement(const std::shared_ptr<NPC> npc, int old_x, int old_y);
};

struct DeathObserver : public IFightObserver {
    std::set<std::shared_ptr<NPC>> dead_npcs;
    void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool res) override;
    void clear();
};