#include "Squirrel.hpp"

#include <iostream>

#include "Bandit.hpp"
#include "common_visitor.hpp"
#include "Elf.hpp"
#include "NPC.hpp"


Squirrel::Squirrel(int x, int y) : NPC("Belka", x, y) {}

Squirrel::Squirrel(std::istream &is) : NPC("Belka", is) {}

bool Squirrel::is_Squirrel() const { return true; }

bool Squirrel::fight(std::shared_ptr<Squirrel> other) {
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

bool Squirrel::fight(std::shared_ptr<Elf> other) {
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

bool Squirrel::fight(std::shared_ptr<Bandit> other) {
    bool is_win = false;
    fight_note(other, is_win);
    if (is_win) {
        other->alive = false;
    } else {
        alive = false;
    }
    return is_win;
}

void Squirrel::accept(CommonVisitor &vis, std::shared_ptr<NPC> npc) {
    vis.visit(std::static_pointer_cast<Squirrel>(std::enable_shared_from_this<NPC>::shared_from_this()), npc);
}

void Squirrel::print() const { std::cout << "Belka at (" << this->x << ", " << this->y << ")"; }

void Squirrel::safe(std::ostream &os) const { os << "Belka " << this->x << " " << this->y << "\n"; }