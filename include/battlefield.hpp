#pragma once

#include <condition_variable>
#include <memory>
#include <mutex>
#include <queue>
#include <set>
#include <shared_mutex>

#include "battle_visitor.hpp"
#include "NPC.hpp"
#include "observers.hpp"


struct SharedPtrLess {
    bool operator()(const std::shared_ptr<NPC> &a, const std::shared_ptr<NPC> &b) const { return a.get() < b.get(); }
};

using NPCSet = std::set<std::shared_ptr<NPC>, SharedPtrLess>;

struct Battlefield {
    NPCSet nps_spis;
    DeathObserver death_observer;
    std::queue<std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>>> fight_queue;
    std::mutex queue_mutex;
    std::condition_variable queue_cv;
    std::shared_mutex bf_mutex;
    BattleVisitor visitor;
    const int MAP_SIZE = 100;
    void add_npc(std::shared_ptr<NPC> npc);
    void delete_npc(std::shared_ptr<NPC> npc);
};