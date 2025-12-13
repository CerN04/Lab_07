#include <gtest/gtest.h>
#include <random>
#include <sstream>

#include "Bandit.hpp"
#include "Elf.hpp"
#include "NPC.hpp"
#include "Squirrel.hpp"
#include "battle_visitor.hpp"
#include "battlefield.hpp"
#include "factory.hpp"
#include "observers.hpp"

//Имитация наблюдателя, чтобы проверить, был ли вызван on_fight
struct MockObserver : public IFightObserver {
    bool called = false;
    bool win_result = false;

    void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool res) override {
        called = true;
        win_result = res;
    }
};

TEST(NPCFactoryTest, CreateAndLoadNPC) {
    auto squirrel = NPCFactory::createNPC("Squirrel", 5, 10);
    ASSERT_NE(squirrel, nullptr);
    EXPECT_TRUE(squirrel->is_Squirrel());
    EXPECT_EQ(squirrel->x, 5);
    EXPECT_EQ(squirrel->y, 10);
    auto elf = NPCFactory::createNPC("Elf", 15, 20);
    ASSERT_NE(elf, nullptr);
    EXPECT_TRUE(elf->is_Elf());
    auto bandit = NPCFactory::createNPC("Bandit", 25, 30);
    ASSERT_NE(bandit, nullptr);
    EXPECT_TRUE(bandit->is_Bandit());
    auto invalid = NPCFactory::createNPC("Unknown", 0, 0);
    EXPECT_EQ(invalid, nullptr);
    std::string line = "Bandit 35 40";
    auto loaded = NPCFactory::loadNPC(line);
    ASSERT_NE(loaded, nullptr);
    EXPECT_TRUE(loaded->is_Bandit());
    EXPECT_EQ(loaded->x, 35);
    EXPECT_EQ(loaded->y, 40);
}

TEST(NPCTypesAndDistancesTest, BasicChecks) {
    Squirrel squirrel(0, 0);
    EXPECT_TRUE(squirrel.is_Squirrel());
    EXPECT_FALSE(squirrel.is_Elf());
    EXPECT_FALSE(squirrel.is_Bandit());
    EXPECT_EQ(squirrel.move_dist(), 5);
    EXPECT_EQ(squirrel.kill_dist(), 5);
    Elf elf(0, 0);
    EXPECT_TRUE(elf.is_Elf());
    EXPECT_EQ(elf.move_dist(), 10);
    EXPECT_EQ(elf.kill_dist(), 50);
    Bandit bandit(0, 0);
    EXPECT_TRUE(bandit.is_Bandit());
    EXPECT_EQ(bandit.move_dist(), 10);
    EXPECT_EQ(bandit.kill_dist(), 10);
}

TEST(NPCRangeTest, IsMurderRange) {
    auto npc1 = std::make_shared<Squirrel>(0, 0);
    auto npc2 = std::make_shared<Elf>(3, 4);
    EXPECT_TRUE(npc1->is_murder_range(npc2, 5));
    EXPECT_TRUE(npc1->is_murder_range(npc2, 6));
    EXPECT_FALSE(npc1->is_murder_range(npc2, 4));
    auto npc3 = std::make_shared<Bandit>(0, 0);
    auto npc4 = std::make_shared<Bandit>(10, 0);
    EXPECT_TRUE(npc3->is_murder_range(npc4, 10));
    EXPECT_FALSE(npc3->is_murder_range(npc4, 9));
}

TEST(FightTest, FixedOutcomeFights) {
    auto squirrel = std::make_shared<Squirrel>(0, 0);
    auto elf = std::make_shared<Elf>(1, 1);
    auto bandit = std::make_shared<Bandit>(2, 2);
    EXPECT_FALSE(squirrel->fight(bandit));
    EXPECT_FALSE(elf->fight(squirrel));
    EXPECT_FALSE(bandit->fight(elf));
}

TEST(FightTest, RandomOutcomeFightsCalled) {
    auto squirrel = std::make_shared<Squirrel>(0, 0);
    auto other_squirrel = std::make_shared<Squirrel>(1, 1);
    auto mock_obs = std::make_shared<MockObserver>();
    squirrel->subscribe(mock_obs);
    squirrel->fight(other_squirrel);
    EXPECT_TRUE(mock_obs->called);
    auto elf = std::make_shared<Elf>(2, 2);
    auto other_elf = std::make_shared<Elf>(3, 3);
    elf->subscribe(mock_obs);
    mock_obs->called = false;
    elf->fight(other_elf);
    EXPECT_TRUE(mock_obs->called);
    auto bandit = std::make_shared<Bandit>(4, 4);
    auto other_bandit = std::make_shared<Bandit>(5, 5);
    bandit->subscribe(mock_obs);
    mock_obs->called = false;
    bandit->fight(other_bandit);
    EXPECT_TRUE(mock_obs->called);
    squirrel->fight(elf);
    EXPECT_TRUE(mock_obs->called);
    elf->fight(bandit);
    EXPECT_TRUE(mock_obs->called);
    bandit->fight(squirrel);
    EXPECT_TRUE(mock_obs->called);
}

TEST(VisitorTest, AcceptVisitFight) {
    BattleVisitor visitor;
    auto squirrel = std::make_shared<Squirrel>(0, 0);
    auto bandit = std::make_shared<Bandit>(1, 1);
    auto console_obs = std::make_shared<ConsoleObserver>();
    squirrel->subscribe(console_obs);
    testing::internal::CaptureStdout();
    squirrel->accept(visitor, bandit);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_FALSE(output.empty());
}

TEST(BattlefieldTest, AddDeleteNPC) {
    Battlefield bf;
    auto npc1 = NPCFactory::createNPC("Elf", 0, 0);
    bf.add_npc(npc1);
    EXPECT_EQ(bf.nps_spis.size(), 1);
    auto npc2 = NPCFactory::createNPC("Bandit", 5, 5);
    bf.add_npc(npc2);
    EXPECT_EQ(bf.nps_spis.size(), 2);
    bf.delete_npc(npc1);
    EXPECT_EQ(bf.nps_spis.size(), 1);
    bf.delete_npc(npc2);
    EXPECT_EQ(bf.nps_spis.size(), 0);
}

TEST(ObserverTest, FightNoteAndDeath) {
    auto attacker = std::make_shared<Elf>(0, 0);
    auto defender = std::make_shared<Squirrel>(1, 1);
    auto console_obs = std::make_shared<ConsoleObserver>();
    auto death_obs = std::make_shared<DeathObserver>();
    attacker->subscribe(console_obs);
    attacker->subscribe(death_obs);
    testing::internal::CaptureStdout();
    attacker->fight_note(defender, true);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("wins") != std::string::npos);
    EXPECT_TRUE(death_obs->dead_npcs.count(defender) > 0);
    death_obs->clear();
    EXPECT_TRUE(death_obs->dead_npcs.empty());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}