#include "Elf.hpp"

#include <iostream>

#include "Bandit.hpp"
#include "common_visitor.hpp"
#include "NPC.hpp"
#include "Squirrel.hpp"


Elf::Elf(int x, int y) : NPC("Elf", x, y) {}

Elf::Elf(std::istream &is) : NPC("Elf", is) {}

bool Elf::is_Elf() const { return true; }

bool Elf::fight(std::shared_ptr<Squirrel> other) {
    bool is_win = false;
    fight_note(other, is_win);
    if (is_win) {
        other->alive = false;
    } else {
        alive = false;
    }
    return is_win;
}

bool Elf::fight(std::shared_ptr<Elf> other) {
    int attack = rand() % 6 + 1;
    int defense = rand() % 6 + 1;
    bool is_win = attack > defense;
    fight_note(other, is_win);
    if (is_win) {
        other->alive = false;
    } else {
        alive = false;
    }
    return is_win;
}

bool Elf::fight(std::shared_ptr<Bandit> other) {
    int attack = rand() % 6 + 1;
    int defense = rand() % 6 + 1;
    bool is_win = attack > defense;
    fight_note(other, is_win);
    if (is_win) {
        other->alive = false;
    } else {
        alive = false;
    }
    return is_win;
}

void Elf::accept(CommonVisitor &vis, std::shared_ptr<NPC> npc) {
    vis.visit(std::static_pointer_cast<Elf>(std::enable_shared_from_this<NPC>::shared_from_this()), npc);
}

void Elf::print() const { std::cout << "Elf at (" << this->x << ", " << this->y << ")"; }

void Elf::safe(std::ostream &os) const { os << "Elf " << this->x << " " << this->y << "\n"; }