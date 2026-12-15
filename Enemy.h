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

};

//　敵テーブル inlineつけないとエラーになる
inline EnemyData enemyTable[] =
{
	// id, name,              atk, hp, def, gold, exp
	{1, "スライム"			, 10  , 7	,1	,1	 , 5},
	{2, "ゴブリン"			, 15  , 8	,2	,3	 ,10},
	{3, "オーク"			, 20  , 10	,4	,10	 ,20},
	{4, "ゴーレム"			, 25  , 15	,8	,20	 ,25},
	{5, "スケルトン"		, 25  , 20	,8	,30	 ,30},
	{6, "Amoung sus"		, 50  , 50	,30	,50	 ,50},
	{7, "スケルトンキング"	, 60  , 80	,15	,100 ,60},
	{8, "オークキング"		, 80  , 100 ,20	,150 ,70},
	{9, "ドラゴン"			, 100 , 150 ,50	,200 ,80},
	{10,"魔王"				, 50 , 100	,10	,500 , 0}


	//	元の値

	/*{1, "スライム"			, 10  , 7	,1	,1	 , 5},
	{2, "ゴブリン"			, 15  , 8	,2	,3	 ,10},
	{3, "オーク"			, 20  , 10	,4	,10	 ,20},
	{4, "ゴーレム"			, 25  , 15	,8	,20	 ,25},
	{5, "スケルトン"		, 30  , 15	,10	,30	 ,30},
	{6, "Amoung sus"		, 50  , 50	,30	,50	 ,50},
	{7, "スケルトンキング"	, 60  , 80	,15	,100 ,60},
	{8, "オークキング"		, 80  , 100 ,20	,150 ,70},
	{9, "ドラゴン"			, 100 , 150 ,50	,200 ,80},*/
	//{10,"魔王"				, 200 , 150	,50	,500 , 0}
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
	int TakeMagicDamage(int damage)
	{
		int actual = (std::max)(1, damage - def / 2);   // 最低1ダメージ
		hp = (std::max)(0, hp - actual);
		return actual;
	}
};