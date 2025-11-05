#pragma once
#include "Item.h"
#include "Enemy.h"
#include <string>
#include <vector>
#include <map>
#include <memory>

class Room {
public:
    enum HazardType {
        NONE,
        POISON,
        CURSED,
        COLD,
        HOT
    }; // Added missing semicolon

private:
    std::string id;
    std::string name;
    std::string description;
    std::map<std::string, std::string> exits;
    std::vector<std::shared_ptr<Item>> items;
    std::vector<std::shared_ptr<Enemy>> enemies;
    bool visited;
    HazardType hazard;
    std::string specialEvent;

public:
    Room(const std::string& id, const std::string& name, const std::string& description);

    // Getters
    const std::string& getId() const { return id; }
    const std::string& getName() const { return name; }
    const std::vector<std::shared_ptr<Item>>& getItems() const { return items; }
    bool isVisited() const { return visited; }
    void setVisited(bool v) { visited = v; }
    HazardType getHazard() const { return hazard; }
    void setHazard(HazardType h) { hazard = h; }
    const std::string& getSpecialEvent() const { return specialEvent; }
    void setSpecialEvent(const std::string& event) { specialEvent = event; }

    // Exits
    void addExit(const std::string& direction, const std::string& roomId);
    std::string getExit(const std::string& direction) const;
    std::vector<std::string> getAvailableExits() const;

    // Items
    void addItem(std::shared_ptr<Item> item);
    std::shared_ptr<Item> takeItem(const std::string& itemName);
    bool hasItem(const std::string& itemName) const;
    void listItems() const;

    // Enemies
    void addEnemy(std::shared_ptr<Enemy> enemy);
    std::shared_ptr<Enemy> getAliveEnemy() const;
    bool hasAliveEnemies() const;
    void removeDeadEnemies();

    // Display
    void displayRoom() const;
    void lookAround() const;
    std::string getHazardDescription() const;
};