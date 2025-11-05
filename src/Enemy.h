#pragma once
#include <string>
#include <random>

class Enemy {
public:
    enum class Type {
        GOBLIN,
		WOLF,
        SKELETON,
        GHOST,
        BOSS
    };

    Enemy(const std::string& name, Type type, int health, int attack, int defense, int goldReward);

    // Combat
    int performAttack();
    void takeDamage(int damage);
    bool alive() const;

  // Getters
    const std::string& getName() const;
    Type getType() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getAttack() const;
    int getDefense() const;
    int getGoldReward() const;

    // Display
    void showStatus() const;
    std::string getTypeString() const;

    // Factory method
    static Enemy createRandomEnemy();
    static Enemy createBoss();

private:
    std::string name;
    Type type;
    int health;
    int maxHealth;
    int attack;
    int defense;
    int goldReward;
    bool isAlive;
    static std::mt19937 rng;
};