#pragma once
#include <algorithm>
#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <random>
#include <limits>
using namespace std;

//　敵のステータス
struct EnemyData {
	int id;
	string name;
	int atk;
	int hp;
	int def;
	int gold;
	int exp;
	int ticketRate;	// チケットのドロップ率（％）
};

//　敵テーブル inlineつけないとエラーになる
inline EnemyData enemyTable[] =
{
	//	１F、４F、７Fは経験値がたまりやすい（階層が上なほど獲得量が多い）
	//  ２F、５，８Fはお金がたまりやすい（階層が上なほど獲得量が多い）
	//	３F、６F、９Fはショップ関係
	// １０Fはボス　倒すとゲームクリア
	// id, name,                  atk,  hp, def, gold, exp, ticketRate
	/*{1,  "元気いっぱいのスライム",   0,   7,   0,    2,  20,  5},
	{2,  "口臭いゴブリン",           0,   8,   0,   20,   5,  5},
	{3,  "中ボス：オーク",           0,  10,   0,   10,  10, 20},
	{4,  "ゴーレム",                 0,  20,   0,   15,  50, 10},
	{5,  "スケルトン",               0,  30,   0,   50,  10, 10},
	{6,  "中ボス：Amoung sus",       0,  50,   0,   35,  30, 30},
	{7,  "スケルトンキング",         0,  80,   0,   30, 100, 15},
	{8,  "オークキング",             0,  90,   0,  100,  30, 15},
	{9,  "中ボス：ドラゴン",         0, 100,   0,  150,  60, 40},
	{10, "魔王",                   100, 200, 100,    0,   0,  0}*/
	{1,  "元気いっぱいのスライム",  10,   7,   1,    2,  20,  1},
	{2,  "口臭いゴブリン",          15,   8,   2,   20,   5,  5},
	{3,  "中ボス：オーク",          20,  10,   5,   10,  10, 20},
	{4,  "ゴーレム",                25,  20,  10,   15,  50,  5},
	{5,  "スケルトン",              25,  30,  20,   50,  10, 10},
	{6,  "中ボス：Amoung sus",      50,  50,  30,   35,  30, 30},
	{7,  "スケルトンキング",        60,  80,  50,   30, 100, 10},
	{8,  "オークキング",            80,  90,  70,  100,  30, 15},
	{9,  "中ボス：ドラゴン",       100, 100,  90,  150,  60, 40},
	{10, "魔王",                   100, 200, 100,    0,   0,  0}
};

//　percent％の確率でtrueを返す
inline bool RollPercent(int percent)
{
	static mt19937 engine(random_device{}());
	uniform_int_distribution<int> dist(1, 100);
	return dist(engine) <= percent;
}

//　所持チケット枚数（ゲーム全体で共有）
inline int ticketCount = 0;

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
	int ticketRate;

	Enemy(const EnemyData& data)
		: name(data.name),
		hp(data.hp),
		atk(data.atk),
		def(data.def),
		gold(data.gold),
		exp(data.exp),
		ticketRate(data.ticketRate)
	{
	}

	//	敵が生きているか
	bool IsAlive() const { return hp > 0; }

	//	特殊攻撃のダメージ（仮：攻撃力の1.5倍）
	int EnemySpecialAttack() const { return atk + atk / 2; }

	//	ダメージを受ける（計算）
	int TakeDamage(int damage)
	{
		int actual = (std::max)(1, damage - def);   // 最低1ダメージ
		hp = (std::max)(0, hp - actual);
		CheckTicketDrop();	// 倒していたら抽選
		return actual;
	}

	int TakeMagicDamage(int damage)
	{
		int actual = (std::max)(1, damage - def / 2);   // 最低1ダメージ
		hp = (std::max)(0, hp - actual);
		CheckTicketDrop();	// 倒していたら抽選
		return actual;
	}

	//	チケットのドロップ抽選（倒した敵1体につき1回だけ）
	bool DropTicket()
	{
		if (IsAlive() || ticketRolled) return false;
		ticketRolled = true;
		return RollPercent(ticketRate);
	}

	int EnemyChargeAttack()
	{
		int chargeDamage = atk * 3; // チャージ攻撃は通常攻撃の3倍のダメージ
		return chargeDamage;
	}
	

private:
	//　倒れていたら抽選して、当たれば枚数を増やす
	void CheckTicketDrop()
	{
		if (DropTicket())
		{
			ticketCount++;
			cout << name << "はチケットを落とした！（所持：" << ticketCount << "枚）\n";
		}
	}

	bool ticketRolled = false;
};

//　チケット交換の商品
struct TicketItem {
	string name;
	int price;	// 必要なチケット枚数
	int atk;	// 攻撃力の上昇量
	int def;	// 防御力の上昇量
	int hp;		// HPの上昇量
};

inline const TicketItem ticketItems[] =
{
	//伝説の剣、伝説の盾、命の果実
	// name,        price, atk, def, hp
	{"神殿の剣",       2,   50,   0,   0},
	{"神殿の盾",       2,    0,  40,   0},
	{"命の雫"  ,       1,    0,   0, 100},
};

//　9Fのチケットショップ
inline void TicketShop(int& tickets, int& atk, int& def, int& hp)
{
	const int count = static_cast<int>(size(ticketItems));

	while (true)
	{
		cout << "\n=== チケットショップ ===  所持チケット：" << tickets << "枚\n";
		for (int i = 0; i < count; i++)
		{
			const TicketItem& item = ticketItems[i];
			cout << i + 1 << ". " << item.name << "（" << item.price << "枚）";
			if (item.atk > 0) cout << " 攻撃+" << item.atk;
			if (item.def > 0) cout << " 防御+" << item.def;
			if (item.hp > 0) cout << " HP+" << item.hp;
			cout << "\n";
		}
		cout << "0. 店を出る\n> ";

		int choice;
		if (!(cin >> choice))
		{
			if (cin.eof()) return;
			cin.clear();
			cin.ignore((numeric_limits<streamsize>::max)(), '\n');
			cout << "数字を入力してください。\n";
			continue;
		}

		if (choice == 0) return;
		if (choice < 1 || choice > count)
		{
			cout << "その番号の商品はありません。\n";
			continue;
		}

		const TicketItem& item = ticketItems[choice - 1];
		if (tickets < item.price)
		{
			cout << "チケットが足りません。\n";
			continue;
		}

		tickets -= item.price;
		atk += item.atk;
		def += item.def;
		hp += item.hp;
		cout << item.name << "を手に入れた！\n";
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
};
