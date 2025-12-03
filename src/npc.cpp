#include "npc.h"
#include <cmath>
#include <stdexcept>

// --- Observer Implementation ---
void TextObserver::onKill(const std::string& killer, const std::string& victim) {
    std::cout << "\n[COMBAT]: " << killer << " убил " << victim << "!" << std::endl;
}

FileObserver::FileObserver() {
    file.open("log.txt", std::ios::app);
}

FileObserver::~FileObserver() {
    if (file.is_open()) file.close();
}

void FileObserver::onKill(const std::string& killer, const std::string& victim) {
    if (file.is_open()) {
        file << killer << " убил " << victim << std::endl;
    }
}

// --- NPC Implementation ---
NPC::NPC(const std::string& n, int _x, int _y) : name(n), x(_x), y(_y) {
    observers.push_back(std::make_shared<TextObserver>());
    observers.push_back(std::make_shared<FileObserver>());
}

const std::string& NPC::getName() const { return name; }
int NPC::getX() const { return x; }
int NPC::getY() const { return y; }

bool NPC::isClose(const std::shared_ptr<NPC>& other, size_t distance) const {
    int dx = x - other->x;
    int dy = y - other->y;
    return (dx * dx + dy * dy) <= (distance * distance);
}

void NPC::notifyKill(const std::shared_ptr<NPC>& victim) {
    for (auto& obs : observers) {
        obs->onKill(name + " (" + getType() + ")", victim->getName() + " (" + victim->getType() + ")");
    }
}

void NPC::save(std::ofstream& os) {
    os << getType() << " " << name << " " << x << " " << y << std::endl;
}

// --- Concrete NPCs Implementation ---
Bear::Bear(const std::string& n, int x, int y) : NPC(n, x, y) {}
void Bear::accept(NPCVisitor& visitor) { visitor.visit(*this); }
std::string Bear::getType() const { return "Bear"; }

Werewolf::Werewolf(const std::string& n, int x, int y) : NPC(n, x, y) {}
void Werewolf::accept(NPCVisitor& visitor) { visitor.visit(*this); }
std::string Werewolf::getType() const { return "Werewolf"; }

Rogue::Rogue(const std::string& n, int x, int y) : NPC(n, x, y) {}
void Rogue::accept(NPCVisitor& visitor) { visitor.visit(*this); }
std::string Rogue::getType() const { return "Rogue"; }

// --- FightVisitor Implementation ---
FightVisitor::FightVisitor(std::shared_ptr<NPC> att) : attacker(att) {}

bool FightVisitor::didKill() const { return killResult; }

// ПРАВИЛА (Вариант 5):
// Разбойник бьет Медведя, Медведь бьет Оборотня, Оборотень бьет Разбойника

void FightVisitor::visit(Bear& defender) {
    // Если нападающий Разбойник -> Медведь умирает
    if (attacker->getType() == "Rogue") killResult = true;
}

void FightVisitor::visit(Werewolf& defender) {
    // Если нападающий Медведь -> Оборотень умирает
    if (attacker->getType() == "Bear") killResult = true;
}

void FightVisitor::visit(Rogue& defender) {
    // Если нападающий Оборотень -> Разбойник умирает
    if (attacker->getType() == "Werewolf") killResult = true;
}

// --- Factory Implementation ---
std::shared_ptr<NPC> NPCFactory::createNPC(const std::string& type, const std::string& name, int x, int y) {
    if (x < 0 || x > 500 || y < 0 || y > 500) {
        throw std::runtime_error("Координаты должны быть от 0 до 500!");
    }
    if (type == "Bear") return std::make_shared<Bear>(name, x, y);
    if (type == "Werewolf") return std::make_shared<Werewolf>(name, x, y);
    if (type == "Rogue") return std::make_shared<Rogue>(name, x, y);
    throw std::runtime_error("Неизвестный тип NPC: " + type);
}