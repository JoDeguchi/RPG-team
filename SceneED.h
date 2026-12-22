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

	void Add(const std::string& item) { items.push_back(item); }

	const std::vector<std::string>& GetItems() const { return items; }

	// レアアイテムは別に保存して、次の周回に引き継ぐ（同じ物は1個だけ）
	void AddRare(const std::string& item)
	{
		if (!HasRare(item)) rareItems.push_back(item);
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