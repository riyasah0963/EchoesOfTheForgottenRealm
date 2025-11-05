#include "Room.h"
#include <iostream>
#include <algorithm>
#include <sstream>

Room::Room(const std::string& id, const std::string& name, const std::string& description)
    : id(id), name(name), description(description), visited(false), hazard(HazardType::NONE) {}

void Room::addExit(const std::string& direction, const std::string& roomId) {
    exits[direction] = roomId;
}

std::string Room::getExit(const std::string& direction) const {
    auto it = exits.find(direction);
    return it != exits.end() ? it->second : "";
}

std::vector<std::string> Room::getAvailableExits() const {
    std::vector<std::string> directions;
    for (const auto& exit : exits) {
    directions.push_back(exit.first);
    }
    return directions;
}

void Room::addItem(std::shared_ptr<Item> item) {
    items.push_back(item);
}

std::shared_ptr<Item> Room::takeItem(const std::string& itemName) {
    auto it = std::find_if(items.begin(), items.end(),
        [&itemName](const auto& item) {
            return item->getName() == itemName;
        });
    
    if (it != items.end()) {
    auto item = *it;
   items.erase(it);
        return item;
    }
    return nullptr;
}

bool Room::hasItem(const std::string& itemName) const {
    return std::any_of(items.begin(), items.end(),
   [&itemName](const auto& item) {
            return item->getName() == itemName;
        });
}

void Room::listItems() const {
    if (!items.empty()) {
        std::cout << "Items in this room:\n";
        for (const auto& item : items) {
         std::cout << "- " << item->getName() << std::endl;
      }
    }
}

void Room::addEnemy(std::shared_ptr<Enemy> enemy) {
    enemies.push_back(enemy);
}

std::shared_ptr<Enemy> Room::getAliveEnemy() const {
    auto it = std::find_if(enemies.begin(), enemies.end(),
        [](const auto& enemy) { return enemy->alive(); });
    return it != enemies.end() ? *it : nullptr;
}

bool Room::hasAliveEnemies() const {
    return std::any_of(enemies.begin(), enemies.end(),
        [](const auto& enemy) { return enemy->alive(); });
}

void Room::removeDeadEnemies() {
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
 [](const auto& enemy) { return !enemy->alive(); }),
        enemies.end());
}

std::string Room::getHazardDescription() const {
    switch (hazard) {
     case POISON:
            return "Poisonous gas fills the air!";
      case CURSED:
            return "A dark curse lingers here...";
        case COLD:
  return "An unnatural chill pervades the area.";
        case HOT:
            return "The heat is oppressive.";
        default:
    return "";
    }
}

void Room::displayRoom() const {
  std::cout << "\n=== " << name << " ===\n";
    std::cout << description << "\n";
    
    if (hazard != HazardType::NONE) {
  std::cout << "\n" << getHazardDescription() << "\n";
    }
    
    if (!items.empty()) {
        std::cout << "\nItems in this room:\n";
        for (const auto& item : items) {
            std::cout << "- " << item->getName() << "\n";
        }
    }
    
    if (hasAliveEnemies()) {
        std::cout << "\nEnemies present:\n";
        for (const auto& enemy : enemies) {
   if (enemy->alive()) {
                std::cout << "- " << enemy->getName() << " (" << enemy->getTypeString() << ")\n";
         }
      }
    }
    
    std::cout << "\nExits: ";
    auto exitList = getAvailableExits();
    for (size_t i = 0; i < exitList.size(); ++i) {
     std::cout << exitList[i];
        if (i < exitList.size() - 1) std::cout << " ";
    }
    std::cout << "\n";
    
    if (!specialEvent.empty()) {
        std::cout << "\n" << specialEvent << "\n";
    }
}

void Room::lookAround() const {
 displayRoom();
}