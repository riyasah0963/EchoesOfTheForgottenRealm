#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Item.h"

class Player {
private:
    std::string name;
    int health;
    int maxHealth;
    int attack;
    int defense;
    int gold;
    std::vector<std::shared_ptr<Item>> inventory;
    std::shared_ptr<Item> equippedWeapon;
    std::vector<std::string> memoryJournal;

public:
    Player(const std::string& name);
    
    // Basic stats
    const std::string& getName() const;
 int getHealth() const;
    int getMaxHealth() const;
    int getAttack() const;
    int getDefense() const;
    int getGold() const;

    // Health management
    void heal(int amount);
    void takeDamage(int damage);
    bool isAlive() const;

    // Inventory management
    void addItem(std::shared_ptr<Item> item);
    bool hasItem(const std::string& itemName) const;
std::shared_ptr<Item> getItem(const std::string& itemName);
    bool removeItem(const std::string& itemName);
    void showInventory() const;

  // Equipment
    void equipWeapon(std::shared_ptr<Item> weapon);
    std::shared_ptr<Item> getEquippedWeapon() const;

    // Memory journal system
    void addMemory(const std::string& memory);
    void showMemoryJournal() const;
  bool hasMemory(const std::string& memory) const;

    // Gold management
  void addGold(int amount);
  bool spendGold(int amount);

    // Save/Load helpers
    std::string getSaveData() const;
    void loadFromData(const std::string& data);
};