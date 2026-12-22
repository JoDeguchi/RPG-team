#pragma once
#include <algorithm>  
#include <iostream>
#include <vector>
#include <string>
#include <ctime>
using namespace std;

//　敵のステータス
struct EnemyData{

	int id;

	string name;

	int atk;


	int hp;

	int def;

	int gold;

	int exp;


	//	魔王の行動分岐に使う変数
	int Boss_hpmax;			//	ラスボスの最大HP
	bool Boss_Useprotect;	//	ラスボスが防御アップを使ったか

};

//　敵テーブル inlineつけないとエラーになる
inline EnemyData enemyTable[] =
{
	//	１F、４F、７Fは経験値がたまりやすい（階層が上なほど獲得量が多い）
	//  ２F、５，８Fはお金がたまりやすい（階層が上なほど獲得量が多い）
	//	３F、６F、９Fはショップ関係
	// １０Fはボス　倒すとゲームクリア
	// id, name,              atk, hp, def, gold, exp
	{1, "元気いっぱいのスライム"	, 10  , 7	,1	 ,2	  ,20},
	{2, "口臭いゴブリン"			, 15  , 8	,2	 ,20  , 5},
	{3, "中ボス：オーク"			, 20  , 10	,5	 ,10  ,10},
	{4, "ゴーレム"					, 25  , 20	,10	 ,15  ,50},
	{5, "スケルトン"				, 25  , 30	,20	 ,50  ,10},
	{6, "中ボス：Amoung sus"		, 50  , 50	,30	 ,35  ,30},
	{7, "スケルトンキング"			, 60  , 80	,50	 ,30  ,100},
	{8, "オークキング"				, 80  , 90  ,70	 ,100 ,30},
	{9, "中ボス：ドラゴン"			, 100 , 100 ,90	 ,150 ,60},
	{10,"魔王"						, 100 , 500	,120 ,0	  ,  0, 100,false},

};

//　敵クラス
class Enemy
{
public:

	string name;
	int hp;
	int atk;
	int def;
	int gold;
	int exp;

	Enemy(const EnemyData& data)
		: name(data.name),
		hp(data.hp),
		atk(data.atk),
		def(data.def),
		gold(data.gold),
		exp(data.exp)
	{
	}

	//	敵が生きているか
	bool IsAlive() const { return hp > 0; }
	//	ダメージを受ける（計算）
	int TakeDamage(int damage)
	{
		int actual = (std::max)(1, damage - def);   // 最低1ダメージ
		hp = (std::max)(0, hp - actual);
		return actual;
	}

	//	




	int TakeMagicDamage(int damage)
	{
		int actual = (std::max)(1, damage - def / 2);   // 最低1ダメージ
		hp = (std::max)(0, hp - actual);
		return actual;
	}

	int EnemySpecialAttack()
	{
		int specialDamage = atk * 2; // 特殊攻撃は通常攻撃の2倍のダメージ
		return specialDamage;
	}

	//	魔王の行動分岐
	
	//	魔王のHP回復行動
	int Boss_Healaction()
	{
		//	HP20回復
		hp += 20;
		return hp;
	}

	//	魔王の防御力アップ
	int Boss_Protect()
	{
		//	防御力を1.2倍にする
		def += def * 1.2;

		//	一回使うと使わないようにするため
		Boss_Useprotect = true;

		return def;

	}
	
	//	ダメージの振れ幅が大きい攻撃
	int Boss_Randattack()
	{
		//　攻撃力0.5～1.5倍のダメージを与える
		int RandDamage = atk / 50 + std::rand() % 100;

		return RandDamage;
	}




};