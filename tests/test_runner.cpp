#include <gtest/gtest.h>
#include <memory>
#include "npc.h"

// Тест: Проверка фабрики
TEST(NPCFactoryTest, ValidCreation) {
    auto bear = NPCFactory::createNPC("Bear", "Misha", 100, 100);
    EXPECT_EQ(bear->getType(), "Bear");
    EXPECT_EQ(bear->getName(), "Misha");
    EXPECT_EQ(bear->getX(), 100);
    EXPECT_EQ(bear->getY(), 100);
}

// Тест: Ошибка координат
TEST(NPCFactoryTest, InvalidCoords) {
    EXPECT_THROW(NPCFactory::createNPC("Bear", "Misha", 600, 100), std::runtime_error);
    EXPECT_THROW(NPCFactory::createNPC("Bear", "Misha", -1, 100), std::runtime_error);
}

// Тест: Медведь убивает Оборотня
TEST(FightRulesTest, BearKillsWerewolf) {
    auto bear = std::make_shared<Bear>("Bear", 0, 0);
    auto werewolf = std::make_shared<Werewolf>("Wolf", 0, 0);
    
    FightVisitor v(bear);
    werewolf->accept(v);
    EXPECT_TRUE(v.didKill()); 
}

// Тест: Оборотень убивает Разбойника
TEST(FightRulesTest, WerewolfKillsRogue) {
    auto werewolf = std::make_shared<Werewolf>("Wolf", 0, 0);
    auto rogue = std::make_shared<Rogue>("Rogue", 0, 0);
    
    FightVisitor v(werewolf);
    rogue->accept(v);
    EXPECT_TRUE(v.didKill()); 
}

// Тест: Разбойник убивает Медведя
TEST(FightRulesTest, RogueKillsBear) {
    auto rogue = std::make_shared<Rogue>("Rogue", 0, 0);
    auto bear = std::make_shared<Bear>("Bear", 0, 0);
    
    FightVisitor v(rogue);
    bear->accept(v);
    EXPECT_TRUE(v.didKill());
}

// Тест: Свои своих не бьют
TEST(FightRulesTest, SameTypePeace) {
    auto b1 = std::make_shared<Bear>("B1", 0, 0);
    auto b2 = std::make_shared<Bear>("B2", 0, 0);
    
    FightVisitor v(b1);
    b2->accept(v);
    EXPECT_FALSE(v.didKill());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}