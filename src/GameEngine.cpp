#include "GameEngine.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <random>

GameEngine::GameEngine() : gameRunning(false), gameWon(false), turnsPlayed(0), finalBossDefeated(false) {}

void GameEngine::startGame() {
    std::cout << "========================================\n";
    std::cout << "   Echoes of the Forgotten Realm\n";
    std::cout << "========================================\n";
    std::cout << "\nYou awaken in a ruined world with no memory...\n";
    std::cout << "Explore, survive, and uncover your forgotten past.\n\n";
    
    std::string playerName;
    std::cout << "Enter your name: ";
    std::getline(std::cin, playerName);
    
    if (playerName.empty()) {
        playerName = "Unknown";
    }
    
    player = std::make_unique<Player>(playerName);
    populateWorld();
    
    currentRoom = rooms["start"];
    currentRoom->setVisited(true);
    gameRunning = true;
    
    std::cout << "\nWelcome, " << playerName << "!\n";
    std::cout << "Type 'help' for available commands.\n\n";
    
    currentRoom->displayRoom();
}

void GameEngine::gameLoop() {
    std::string input;
    std::cout << "\n> ";
    std::getline(std::cin, input);
    
    if (input.empty()) return;
    
    std::vector<std::string> command = parseCommand(input);
    processCommand(command);
    
    if (gameRunning) {
        checkRoomHazards();
        checkWinCondition();
    }
}

std::vector<std::string> GameEngine::parseCommand(const std::string& input) {
    std::vector<std::string> parts;
    std::string word;
    std::istringstream iss(input);

    while (iss >> word) {
     parts.push_back(toLowerCase(word));
    }
    
    return parts;
}

void GameEngine::processCommand(const std::vector<std::string>& command) {
  if (command.empty()) return;
    
    const std::string& action = command[0];
  std::string arg = command.size() > 1 ? command[1] : "";
    
    if (action == "look" || action == "l") {
      handleLook();
}
    else if (action == "move" || action == "go" || action == "m" ||
     action == "north" || action == "n" ||
   action == "south" || action == "s" ||
          action == "east" || action == "e" ||
        action == "west" || action == "w") {
    
        std::string direction = arg;
        if (action == "north" || action == "n") direction = "north";
        else if (action == "south" || action == "s") direction = "south";
   else if (action == "east" || action == "e") direction = "east";
        else if (action == "west" || action == "w") direction = "west";
        
        handleMove(direction);
    }
    else if (action == "take" || action == "get" || action == "pick") {
        handleTake(arg);
    }
    else if (action == "use") {
        handleUse(arg);
    }
    else if (action == "inventory" || action == "i" || action == "inv") {
        handleInventory();
    }
    else if (action == "attack" || action == "fight") {
        handleAttack(arg);
    }
 else if (action == "memory" || action == "journal") {
    handleMemory();
    }
    else if (action == "status" || action == "stats") {
        displayGameInfo();
    }
    else if (action == "help" || action == "h") {
        handleHelp();
    }
    else if (action == "quit" || action == "q") {
   handleQuit();
    }
    else {
     std::cout << "I don't understand that command. Type 'help' for available commands.\n";
    }
}

void GameEngine::handleMove(const std::string& direction) {
    if (direction.empty()) {
    std::cout << "Move where? (north, south, east, west)\n";
        return;
    }
    
 if (currentRoom->hasAliveEnemies()) {
        std::cout << "You can't leave while enemies are present!\n";
        return;
    }
    
    std::string nextRoomId = currentRoom->getExit(direction);
    if (nextRoomId.empty()) {
   std::cout << "You can't go that way.\n";
    return;
    }
    
    auto it = rooms.find(nextRoomId);
    if (it != rooms.end()) {
        currentRoom = it->second;
        handleLook();
      turnsPlayed++;
    }
}

void GameEngine::handleLook() {
    currentRoom->displayRoom();
}

void GameEngine::handleTake(const std::string& itemName) {
    if (itemName.empty()) {
        std::cout << "Take what?\n";
     return;
  }
    
    // Convert item name to lowercase for case-insensitive comparison
    std::string lowerItemName = toLowerCase(itemName);
    
    // Find the complete item name that matches the input
    std::shared_ptr<Item> foundItem = nullptr;
    std::string completeItemName;
 
for (const auto& item : currentRoom->getItems()) {
        std::string itemLower = toLowerCase(item->getName());
        if (itemLower.find(lowerItemName) != std::string::npos) {
       foundItem = item;
   completeItemName = item->getName();
   break;
        }
    }
    
    if (foundItem) {
  auto item = currentRoom->takeItem(completeItemName);
        if (item) {
            player->addItem(item);
            
   // Check for memory triggers
            if (item->getName() == "rusty sword") {
            player->addMemory("You remember wielding this blade in battle against the Shadow Forces...");
       } else if (item->getName() == "ancient key") {
        player->addMemory("This key once opened the doors to your forgotten castle...");
            }
            
         // Auto-equip weapons if no weapon is currently equipped
    if (item->getType() == Item::Type::WEAPON) {
       player->equipWeapon(item);
            }
        }
    } else {
        std::cout << "There's no " << itemName << " here.\n";
    }
}

void GameEngine::handleUse(const std::string& itemName) {
    if (itemName.empty()) {
  std::cout << "Use what?\n";
        return;
    }
    
    auto item = player->getItem(itemName);
 if (!item) {
        std::cout << "You don't have a " << itemName << ".\n";
        return;
    }
    
    switch (item->getType()) {
        case Item::Type::POTION:
          player->heal(item->getEffect());
      std::cout << "You used " << item->getName() << " and restored " 
 << item->getEffect() << " health.\n";
            player->removeItem(itemName);
  break;
          
        case Item::Type::KEY:
        // Handle key usage based on special events
     if (!currentRoom->getSpecialEvent().empty()) {
    // Implement key-specific logic here
    std::cout << "The key fits perfectly!\n";
player->removeItem(itemName);
  }
       else {
                std::cout << "There's nothing to use the key on here.\n";
        }
      break;
        
        default:
            std::cout << "You can't use that item.\n";
            break;
    }
}

void GameEngine::handleAttack(const std::string& target) {
    auto enemy = currentRoom->getAliveEnemy();
    if (!enemy) {
        std::cout << "There's nothing to attack here.\n";
        return;
    }
    
    handleCombat(enemy);
}

bool GameEngine::playerAttack(std::shared_ptr<Enemy> enemy) {
    int damage = player->getAttack();
    enemy->takeDamage(damage);
    
    std::cout << "You attack the " << enemy->getName() 
        << " for " << damage << " damage!\n";
              
 if (!enemy->alive()) {
   std::cout << "You defeated the " << enemy->getName() << "!\n";
        player->addGold(enemy->getGoldReward());
std::cout << "You found " << enemy->getGoldReward() << " gold!\n";
     currentRoom->removeDeadEnemies();
   return true;
    }
    return false;
}

bool GameEngine::enemyAttack(std::shared_ptr<Enemy> enemy) {
    int damage = enemy->performAttack();
    player->takeDamage(damage);
    
    std::cout << "The " << enemy->getName() << " attacks you for " 
       << damage << " damage!\n";
        
    if (!player->isAlive()) {
        std::cout << "You have been defeated...\n";
        endGame(false);
        return true;
    }
    return false;
}

void GameEngine::handleCombat(std::shared_ptr<Enemy> enemy) {
    std::cout << "\n*** COMBAT BEGINS ***\n";
    enemy->showStatus();
    std::cout << "**********************\n";
    
    while (true) {
        std::cout << "\nWhat do you want to do?\n";
  std::cout << "1. Attack\n";
        std::cout << "2. Use item\n";
        std::cout << "3. Try to flee\n";
        std::cout << "> ";
        
 std::string choice;
        std::getline(std::cin, choice);
        
   if (choice == "1") {
          if (playerAttack(enemy)) break;
       if (enemyAttack(enemy)) break;
        }
        else if (choice == "2") {
            player->showInventory();
       std::cout << "Use which item? (or press Enter to cancel)\n> ";
    std::string itemName;
       std::getline(std::cin, itemName);
     if (!itemName.empty()) {
         handleUse(itemName);
        if (enemyAttack(enemy)) break;
            }
        }
        else if (choice == "3") {
      std::cout << "You attempt to flee...\n";
            if (std::rand() % 2 == 0) {
    std::cout << "You managed to escape!\n";
                break;
            }
            else {
        std::cout << "You couldn't escape!\n";
            if (enemyAttack(enemy)) break;
            }
      }
    }
}

void GameEngine::handleInventory() {
    player->showInventory();
}

void GameEngine::handleMemory() {
    player->showMemoryJournal();
}

void GameEngine::handleHelp() {
    std::cout << "\n=== AVAILABLE COMMANDS ===\n";
    std::cout << "Movement:\n";
    std::cout << "  move [direction] / go [direction] / [direction]\n";
    std::cout << "  north/n, south/s, east/e, west/w\n";
    std::cout << "\nInteraction:\n";
    std::cout << "  look/l - Examine your surroundings\n";
 std::cout << "  take [item] / get [item] - Pick up an item\n";
    std::cout << "  use [item] - Use an item from inventory\n";
    std::cout << "  attack - Fight enemies\n";
    std::cout << "\nInfo:\n";
    std::cout << "  inventory/i - Show your items\n";
    std::cout << "  memory/journal - View recovered memories\n";
    std::cout << "  status/stats - Show character status\n";
    std::cout << "\nGame:\n";
    std::cout << "  help/h - Show this help\n";
    std::cout << "  quit/q - Exit game\n";
    std::cout << "=========================\n";
}

void GameEngine::handleQuit() {
    std::cout << "Are you sure you want to quit? (y/n)\n";
    std::string response;
    std::getline(std::cin, response);
    if (response == "y" || response == "Y") {
        endGame(false);
    }
}

void GameEngine::endGame(bool won) {
    gameRunning = false;
    gameWon = won;
    
    if (won) {
        std::cout << "\nCongratulations! You have completed your quest!\n";
    }
else {
    std::cout << "\nGame Over.\n";
    }
    
    std::cout << "Thanks for playing!\n";
}

void GameEngine::checkRoomHazards() {
    auto hazard = currentRoom->getHazard();
    if (hazard != Room::HazardType::NONE) {
        switch (hazard) {
        case Room::HazardType::POISON:
   case Room::HazardType::CURSED:
 player->takeDamage(2);
    break;
   case Room::HazardType::COLD:
   case Room::HazardType::HOT:
         player->takeDamage(1);
  break;
         default:
             break;
        }
        
        if (!player->isAlive()) {
            endGame(false);
        }
    }
}

void GameEngine::checkWinCondition() {
    if (finalBossDefeated) {
        endGame(true);
    }
}

std::string GameEngine::toLowerCase(const std::string& str) {
    std::string lower = str;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    return lower;
}

// These methods would be implemented based on your specific game design
void GameEngine::loadRooms() {
    // Create and connect rooms
    rooms["start"] = std::make_shared<Room>("start", "Starting Chamber", 
        "You awaken in a dimly lit chamber. Ancient runes glow faintly on the walls.");
        
 rooms["north"] = std::make_shared<Room>("north", "Northern Corridor",
        "A long corridor stretches before you, lined with broken statues.");
     
    rooms["east"] = std::make_shared<Room>("east", "Eastern Chamber",
        "This chamber appears to be an old armory, now mostly empty.");
    
    rooms["temple"] = std::make_shared<Room>("temple", "Ancient Temple",
        "Crumbling stone pillars support a partially collapsed roof. Ancient runes glow faintly on the walls.");
    
    rooms["chamber"] = std::make_shared<Room>("chamber", "Hidden Chamber",
   "A secret chamber revealed by the ancient key. Mystical energy fills the air.");
    
    // Add connections
    rooms["start"]->addExit("north", "north");
    rooms["start"]->addExit("east", "east");
    rooms["north"]->addExit("south", "start");
    rooms["east"]->addExit("west", "start");
    rooms["east"]->addExit("north", "temple");
    rooms["temple"]->addExit("south", "east");
}

void GameEngine::loadItems() {
    // Create initial items
    auto sword = std::make_shared<Item>("rusty sword", "An old but serviceable blade", 
       Item::Type::WEAPON, 10, 5);
    auto potion = std::make_shared<Item>("health potion", "A red healing potion.", 
   Item::Type::POTION, 15, 20);
    
    // Add items to rooms
 rooms["start"]->addItem(sword);
    rooms["east"]->addItem(potion);
}

void GameEngine::populateWorld() {
    // Create rooms
    auto village = std::make_shared<Room>("village", "Wrecked Village", 
    "You stand in the ruins of what was once a thriving village. Collapsed houses and broken carts litter the area.");
    
  auto forest = std::make_shared<Room>("forest", "Misty Forest", 
        "Dense fog swirls between ancient trees. Strange shadows dance between the branches.");
    
    auto temple = std::make_shared<Room>("temple", "Abandoned Temple", 
      "Crumbling stone pillars support a partially collapsed roof. Ancient runes glow faintly on the walls.");
    
    auto cave = std::make_shared<Room>("cave", "Underground Cave", 
        "Dark tunnels stretch into the depths. Water drips steadily from stalactites.");
    
    auto keep = std::make_shared<Room>("keep", "Ruined Keep", 
        "The once-mighty fortress now lies in ruins. Shadows gather with unnatural purpose.");
    
    // Set up connections
    village->addExit("north", "forest");
    village->addExit("east", "temple");
    
    forest->addExit("south", "village");
    forest->addExit("east", "keep");
    forest->addExit("north", "cave");
    
    temple->addExit("west", "village");
    temple->addExit("north", "keep");
    
 cave->addExit("south", "forest");
    
    keep->addExit("south", "temple");
    keep->addExit("west", "forest");
    
 // Add hazards
    cave->setHazard(Room::HazardType::COLD);
    keep->setHazard(Room::HazardType::CURSED);
    
    // Add items
    village->addItem(std::make_shared<Item>("rusty sword", "An old but serviceable blade", 
 Item::Type::WEAPON, 10, 5));
    
    forest->addItem(std::make_shared<Item>("iron dagger", "A sharp, well-balanced dagger", 
 Item::Type::WEAPON, 20, 7));
    
    temple->addItem(std::make_shared<Item>("ancient key", "An ornate key humming with power", 
        Item::Type::KEY, 0, 0));
    
    cave->addItem(std::make_shared<Item>("health potion", "A red healing potion", 
        Item::Type::POTION, 15, 20));
    
    keep->addItem(std::make_shared<Item>("legendary blade", "A powerful magical sword", 
        Item::Type::WEAPON, 100, 15));
    
  // Add enemies
    forest->addEnemy(std::make_shared<Enemy>(Enemy::createRandomEnemy()));
    cave->addEnemy(std::make_shared<Enemy>(Enemy::createRandomEnemy()));
    keep->addEnemy(std::make_shared<Enemy>(Enemy::createBoss()));
    
    // Store rooms
    rooms["village"] = village;
    rooms["forest"] = forest;
    rooms["temple"] = temple;
    rooms["cave"] = cave;
    rooms["keep"] = keep;
}

void GameEngine::handleSave() {
    std::cout << "Game saved.\n";
    // TODO: Implement actual save functionality
}

void GameEngine::handleLoad() {
    std::cout << "Game loaded.\n";
    // TODO: Implement actual load functionality
}

void GameEngine::displayGameInfo() {
    std::cout << "\n=== CHARACTER STATUS ===\n";
    std::cout << "Name: " << player->getName() << "\n";
    std::cout << "Health: " << player->getHealth() << "/" << player->getMaxHealth() << "\n";
    std::cout << "Attack: " << player->getAttack() << "\n";
    std::cout << "Defense: " << player->getDefense() << "\n";
    std::cout << "Gold: " << player->getGold() << "\n";
    std::cout << "Current Location: " << currentRoom->getName() << "\n";
 std::cout << "Turns Played: " << turnsPlayed << "\n";
    std::cout << "========================\n";
}