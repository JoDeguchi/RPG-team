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

	//  名前
    std::string name;
    //  最大HP
    int maxHp;
    //  今のHP
    int hp;
    //  ATK
    int attack;
    //  DEF
    int def;
    //  MP
    int mp;

    //  プレイヤの初期値（名前、最大HP、ATK、DEF、MP）
    Character(const std::string& n, int maxHpValue, 
        int attackValue, int defValue, int mpValue);

    //  プレイヤーが生きているかどうか
    bool IsAlive() const;

	//  プレイヤーがダメージを受ける時の処理
    int TakeDamage(int damage);
    //  プレイヤーが魔法ダメージを受けるときの処理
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
    //  経験値
    int exp = 0;
    //  金
    int gold = 0;
    //  ポーション（初期値３）
    int potions = 3;
    //  MPポーション
	int mppotions = 0;
    //  シールドポーション
	int defensepotions = 0;
    //  力ポーション
    int atkpotions = 0;


	//  上で設定したステータスを初期値として設定する
    explicit Player(const std::string& name);

    void GainExp(int amount);
	
    //	ポーションを使う
    bool UsePotion();

    bool UseMagic();
  

};
