#pragma once
#include "GameState.h"
#include <algorithm>
#include <fstream>
#include <string>
#include <vector>

class GameManager;

// 入手したアイテムを保存する（シーンが切り替わっても残る）
class Inventory
{
public:
	static Inventory& Instance()
	{
		static Inventory instance;
		return instance;
	}

	static const int MAX_PER_ITEM = 3; // 通常アイテム1種類あたりの上限

	// 上限に達していたら追加せず false を返す
	bool Add(const std::string& item)
	{
		if (IsFull(item)) return false;
		items.push_back(item);
		Save();
		return true;
	}

	bool IsFull(const std::string& item) const
	{
		return std::count(items.begin(), items.end(), item) >= MAX_PER_ITEM;
	}

	const std::vector<std::string>& GetItems() const { return items; }

	// レアアイテムは別に保存して、次の周回に引き継ぐ（同じ物は1個だけ）
	void AddRare(const std::string& item)
	{
		if (HasRare(item)) return;
		rareItems.push_back(item);
		Save();
	}

	bool HasRare(const std::string& item) const
	{
		return std::find(rareItems.begin(), rareItems.end(), item) != rareItems.end();
	}

	const std::vector<std::string>& GetRareItems() const { return rareItems; }

private:
	Inventory() { Load(); } // 起動後、最初に使うときに読み込む

	// 1行に1個。N＝通常、R＝レア
	void Save() const
	{
		std::ofstream file("inventory.txt");
		for (const auto& item : items)     file << "N " << item << '\n';
		for (const auto& item : rareItems) file << "R " << item << '\n';
	}

	void Load()
	{
		std::ifstream file("inventory.txt"); // 無ければ何も読まない
		std::string line;
		while (std::getline(file, line))
		{
			if (line.size() < 3) continue;
			if (line[0] == 'N' && !IsFull(line.substr(2))) items.push_back(line.substr(2));
			if (line[0] == 'R') rareItems.push_back(line.substr(2));
		}
	}
	std::vector<std::string> items;
	std::vector<std::string> rareItems;
};

class SceneED : public GameState
{
public:
	void Enter() override;

	void Update(GameManager* manager, float deltaTime) override;

	void Exit() override;

	const std::string GetName() const override
	{
		return "Result";
	}

};