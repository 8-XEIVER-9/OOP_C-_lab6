#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <string>

// Предварительное объявление классов, чтобы Visitor знал о них
class Bear;
class Werewolf;
class Rogue;

// --- Observer Pattern ---
class IFightObserver {
public:
    virtual void onKill(const std::string& killer, const std::string& victim) = 0;
    virtual ~IFightObserver() = default;
};

class TextObserver : public IFightObserver {
public:
    void onKill(const std::string& killer, const std::string& victim) override;
};

class FileObserver : public IFightObserver {
    std::ofstream file;
public:
    FileObserver();
    ~FileObserver();
    void onKill(const std::string& killer, const std::string& victim) override;
};

// --- Visitor Pattern Interface ---
class NPCVisitor {
public:
    virtual void visit(Bear& bear) = 0;
    virtual void visit(Werewolf& werewolf) = 0;
    virtual void visit(Rogue& rogue) = 0;
    virtual ~NPCVisitor() = default;
};

// --- NPC Base Class ---
class NPC {
protected:
    std::string name;
    int x, y;
    std::vector<std::shared_ptr<IFightObserver>> observers;

public:
    NPC(const std::string& n, int _x, int _y);
    virtual ~NPC() = default;

    virtual void accept(NPCVisitor& visitor) = 0;
    virtual std::string getType() const = 0;

    const std::string& getName() const;
    int getX() const;
    int getY() const;

    bool isClose(const std::shared_ptr<NPC>& other, size_t distance) const;
    void notifyKill(const std::shared_ptr<NPC>& victim);
    virtual void save(std::ofstream& os);
};

// --- Concrete NPCs ---
class Bear : public NPC {
public:
    Bear(const std::string& n, int x, int y);
    void accept(NPCVisitor& visitor) override;
    std::string getType() const override;
};

class Werewolf : public NPC {
public:
    Werewolf(const std::string& n, int x, int y);
    void accept(NPCVisitor& visitor) override;
    std::string getType() const override;
};

class Rogue : public NPC {
public:
    Rogue(const std::string& n, int x, int y);
    void accept(NPCVisitor& visitor) override;
    std::string getType() const override;
};

// --- Fight Logic Visitor ---
class FightVisitor : public NPCVisitor {
    std::shared_ptr<NPC> attacker;
    bool killResult = false;

public:
    FightVisitor(std::shared_ptr<NPC> att);
    bool didKill() const;

    void visit(Bear& defender) override;
    void visit(Werewolf& defender) override;
    void visit(Rogue& defender) override;
};

// --- Factory ---
class NPCFactory {
public:
    static std::shared_ptr<NPC> createNPC(const std::string& type, const std::string& name, int x, int y);
};