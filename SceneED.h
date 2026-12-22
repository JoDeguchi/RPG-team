#pragma once
#include "GameState.h"
#include <algorithm>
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
	}

	bool HasRare(const std::string& item) const
	{
		return std::find(rareItems.begin(), rareItems.end(), item) != rareItems.end();
	}

	const std::vector<std::string>& GetRareItems() const { return rareItems; }

private:
	Inventory() = default;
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