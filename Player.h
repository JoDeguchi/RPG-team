#pragma once
#include <iostream>

#include <string>

#include <vector>

#include <array>

#include <algorithm>

// ==============================

// データテーブル

// ==============================
class Character

{

public:

    std::string name;

    int maxHp;

    int hp;

    int attack;

    int def;

    int mp;

    Character(const std::string& n, int maxHpValue, 
        int attackValue, int defValue, int mpValue);

    bool IsAlive() const;

    int TakeDamage(int damage);

	int TakeMagicDamage(int damage);

};
// ==============================

// プレイヤー

// ==============================


class Player : public Character

{

public:

    int level = 1;

    int exp = 0;

    int gold = 0;

    int potions = 2;

    explicit Player(const std::string& name);

    void GainExp(int amount);
	//	ポーションを使う
    bool UsePotion();

    bool UseMagic();
  

};
