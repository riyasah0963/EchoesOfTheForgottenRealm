#include "Player.h"
#include <iostream>
#include <sstream>

Player::Player(const std::string& name)
  : name(name), health(100), maxHealth(100), attack(5), defense(2), gold(0) {
}

const std::string& Player::getName() const {
    return name;
}

int Player::getHealth() const {
    return health;
}

int Player::getMaxHealth() const {
    return maxHealth;
}

int Player::getAttack() const {
    int totalAttack = attack;
    if (equippedWeapon) {
      totalAttack += equippedWeapon->getEffect();
    }
    return totalAttack;
}

int Player::getDefense() const {
    return defense;
}

int Player::getGold() const {
 return gold;
}

void Player::heal(int amount) {
    health = std::min(health + amount, maxHealth);
}

void Player::takeDamage(int damage) {
    damage = std::max(0, damage - defense);
    health -= damage;
    if (health < 0) health = 0;
}

bool Player::isAlive() const {
    return health > 0;
}

void Player::addItem(std::shared_ptr<Item> item) {
    inventory.push_back(item);
}

bool Player::hasItem(const std::string& itemName) const {
    for (const auto& item : inventory) {
        if (item->getName() == itemName) return true;
    }
    return false;
}

std::shared_ptr<Item> Player::getItem(const std::string& itemName) {
    for (const auto& item : inventory) {
        if (item->getName() == itemName) return item;
    }
    return nullptr;
}

bool Player::removeItem(const std::string& itemName) {
    for (auto it = inventory.begin(); it != inventory.end(); ++it) {
        if ((*it)->getName() == itemName) {
          if (*it == equippedWeapon) {
     equippedWeapon = nullptr;
        }
     inventory.erase(it);
        return true;
        }
    }
    return false;
}

void Player::showInventory() const {
    std::cout << "\n=== INVENTORY ===\n";
    std::cout << "Gold: " << gold << "\n";
    
    if (equippedWeapon) {
      std::cout << "Equipped Weapon: " << equippedWeapon->getName() 
       << " (+" << equippedWeapon->getEffect() << " attack)\n";
    }
    
    std::cout << "Items:\n";
    for (const auto& item : inventory) {
      std::cout << "- " << item->getName();
        if (item->getEffect() > 0) {
            std::cout << " [Effect: " << item->getEffect() << "]";
        }
        std::cout << "\n";
    }
    std::cout << "=================\n";
}

void Player::equipWeapon(std::shared_ptr<Item> weapon) {
    if (weapon->getType() == Item::Type::WEAPON) {
 equippedWeapon = weapon;
    }
}

std::shared_ptr<Item> Player::getEquippedWeapon() const {
    return equippedWeapon;
}

void Player::addMemory(const std::string& memory) {
    memoryJournal.push_back(memory);
    std::cout << "\n*** MEMORY RECOVERED ***\n";
    std::cout << memory << "\n";
    std::cout << "**********************\n";
}

void Player::showMemoryJournal() const {
    if (memoryJournal.empty()) {
        std::cout << "Your memory journal is empty...\n";
        return;
    }
    
    std::cout << "\n=== MEMORY JOURNAL ===\n";
    for (const auto& memory : memoryJournal) {
        std::cout << "* " << memory << "\n";
    }
    std::cout << "====================\n";
}

bool Player::hasMemory(const std::string& memory) const {
    return std::find(memoryJournal.begin(), memoryJournal.end(), memory) != memoryJournal.end();
}

void Player::addGold(int amount) {
    gold += amount;
}

bool Player::spendGold(int amount) {
    if (gold >= amount) {
        gold -= amount;
        return true;
    }
    return false;
}

std::string Player::getSaveData() const {
    std::stringstream ss;
    ss << name << "|" << health << "|" << maxHealth << "|" << attack << "|" 
       << defense << "|" << gold;
    return ss.str();
}

void Player::loadFromData(const std::string& data) {
    std::stringstream ss(data);
    std::string segment;
    std::vector<std::string> parts;
    
    while (std::getline(ss, segment, '|')) {
   parts.push_back(segment);
    }
    
    if (parts.size() >= 6) {
        name = parts[0];
        health = std::stoi(parts[1]);
        maxHealth = std::stoi(parts[2]);
        attack = std::stoi(parts[3]);
        defense = std::stoi(parts[4]);
        gold = std::stoi(parts[5]);
  }
}