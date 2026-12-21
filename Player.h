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

	// (名前、HP、攻撃、防御、MP)
    std::string name;

    int maxHp;

    int hp;

    int attack;

    int def;

    int mp;

    //  プレイヤの値初期値を判定する。

    Character(const std::string& n, int maxHpValue, 
        int attackValue, int defValue, int mpValue);

    //  生きているかどうか
    bool IsAlive() const;

	//  ダメージを受ける時の処理
    int TakeDamage(int damage);

	int TakeMagicDamage(int damage);

};
// ==============================

// プレイヤー

// ==============================


class Player : public Character

{

public:
    //  (レベル、所持経験値、所持金、ポーション数)
    int level = 1;

    int exp = 0;

    int gold = 0;

    int potions = 3;
	int mppotions = 0;
	int defensepotions = 0;

    int atkpotions = 0;

	int defensepotions = 0;

	int mppotions = 0;


	//  上で設定したステータスを初期値として設定する
    explicit Player(const std::string& name);

    void GainExp(int amount);
	
    //	ポーションを使う
    bool UsePotion();

    bool UseMagic();
  

};
