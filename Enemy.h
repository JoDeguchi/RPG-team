#pragma once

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

//　敵テーブル
EnemyData enemyTable[] =
{
	{1, "スライム", 10, 7,1,1,5},
	{2, "ゴブリン", 15, 8,3,3,10},
	{3, "オーク", 20, 10,5,10,20},
	{4, "ゴーレム", 40, 20,15,15,25},
	{5, "スケルトン", 30, 15,15,20,30},
	{6, "Amoung sus", 100, 0,0,0,0},
	{7, "スケルトンキング", 60, 0,0,0,0},
	{8, "オークキング", 80, 0,0,0,0},
	{9, "ドラゴン", 100, 0,0,0,0},
	{10,"魔王",200, 0,0,0,0}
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
};