#include "npc.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

class Dungeon {
    std::vector<std::shared_ptr<NPC>> npcs;

public:
    void addNPC(const std::string& type, const std::string& name, int x, int y) {
        try {
            npcs.push_back(NPCFactory::createNPC(type, name, x, y));
            std::cout << "Добавлен: " << name << " (" << type << ") [" << x << "," << y << "]\n";
        } catch (const std::exception& e) {
            std::cerr << "Ошибка: " << e.what() << std::endl;
        }
    }

    void saveToFile(const std::string& filename) {
        std::ofstream file(filename);
        if (file.is_open()) {
            file << npcs.size() << std::endl;
            for (const auto& npc : npcs) {
                npc->save(file);
            }
            std::cout << "Сохранено в " << filename << std::endl;
        }
    }

    void loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (file.is_open()) {
            npcs.clear();
            size_t count;
            if (!(file >> count)) return;
            
            std::string type, name;
            int x, y;
            while (count-- && file >> type >> name >> x >> y) {
                addNPC(type, name, x, y);
            }
            std::cout << "Загружено из " << filename << std::endl;
        } else {
            std::cout << "Файл не найден." << std::endl;
        }
    }

    void printList() {
        std::cout << "\n--- Список NPC ---\n";
        for (const auto& npc : npcs) {
            std::cout << npc->getType() << " " << npc->getName() 
                      << " (" << npc->getX() << ", " << npc->getY() << ")\n";
        }
        std::cout << "------------------\n";
    }

    void startBattle(int distance) {
        std::cout << "\n--- НАЧАЛО БОЯ (Дистанция: " << distance << ") ---\n";
        std::set<std::shared_ptr<NPC>> dead;

        for (const auto& attacker : npcs) {
            for (const auto& defender : npcs) {
                if (attacker != defender && 
                    attacker->isClose(defender, distance) && 
                    dead.find(attacker) == dead.end() && 
                    dead.find(defender) == dead.end()) {
                    
                    FightVisitor visitor(attacker);
                    defender->accept(visitor);

                    if (visitor.didKill()) {
                        attacker->notifyKill(defender);
                        dead.insert(defender);
                    }
                }
            }
        }

        if (!dead.empty()) {
            auto it = std::remove_if(npcs.begin(), npcs.end(), 
                [&dead](const std::shared_ptr<NPC>& npc) {
                    return dead.find(npc) != dead.end();
                });
            npcs.erase(it, npcs.end());
            std::cout << "Бой завершен. Погибло: " << dead.size() << "\n";
        } else {
            std::cout << "Бой завершен. Жертв нет.\n";
        }
    }
};

int main() {
    Dungeon dungeon;
    int choice;
    
    while (true) {
        std::cout << "\n1. Добавить NPC\n2. Сохранить\n3. Загрузить\n4. Показать всех\n5. Бой\n6. Выход\nВыбор: ";
        std::cin >> choice;

        if (std::cin.fail()) { // Защита от ввода букв
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            continue;
        }

        if (choice == 1) {
            std::string type, name;
            int x, y;
            std::cout << "Тип (Bear, Werewolf, Rogue): ";
            std::cin >> type;
            std::cout << "Имя: ";
            std::cin >> name;
            std::cout << "X (0-500): "; std::cin >> x;
            std::cout << "Y (0-500): "; std::cin >> y;
            dungeon.addNPC(type, name, x, y);
        }
        else if (choice == 2) dungeon.saveToFile("dungeon.txt");
        else if (choice == 3) dungeon.loadFromFile("dungeon.txt");
        else if (choice == 4) dungeon.printList();
        else if (choice == 5) {
            int dist;
            std::cout << "Дистанция боя: ";
            std::cin >> dist;
            dungeon.startBattle(dist);
        }
        else if (choice == 6) break;
    }
    return 0;
}