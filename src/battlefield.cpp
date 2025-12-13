#include "battlefield.hpp"

#include "battle_visitor.hpp"


void Battlefield::add_npc(std::shared_ptr<NPC> new_npc) { nps_spis.insert(new_npc); }

void Battlefield::delete_npc(std::shared_ptr<NPC> npc) { nps_spis.erase(npc); }