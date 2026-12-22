#include "SceneED.h"
#include "SceneOP.h"
#include "GameManager.h"
#include <iostream>
#include <memory>
#include <random>

namespace
{
	const double DROP_RATE = 0.3; // ドロップ確率（30%）
	const double RARE_RATE = 0.2; // ドロップしたうちレアになる確率（20%）

	void TryDropItem()
	{
		// 乱数生成器は一度だけ初期化する
		static std::mt19937 rng(std::random_device{}());

		std::bernoulli_distribution drop(DROP_RATE);
		if (!drop(rng))
		{
			std::cout << "アイテムは手に入らなかった……" << std::endl;
			return;
		}

		std::bernoulli_distribution rare(RARE_RATE);
		if (rare(rng))
		{
			//勇者の剣
			Inventory::Instance().AddRare("幸運の剣");
			std::cout << "レアアイテム「幸運の剣」を手に入れた！" << std::endl;
			return;
		}
		//回復薬、力の種、守りの盾
		const std::vector<std::string> table = { "神秘の薬草", "力の源", "鋼の盾" };
		std::uniform_int_distribution<std::size_t> pick(0, table.size() - 1);
		const std::string& item = table[pick(rng)];

		if (Inventory::Instance().Add(item))
		{
			std::cout << item << "を手に入れた！" << std::endl;
		}
		else
		{
			std::cout << item << "はこれ以上持てない（上限3個）" << std::endl;
		}
	}
}

void SceneED::Enter()
{
	std::cout << "勝利！！" << std::endl;
	TryDropItem(); // Enterで抽選するので、クリアごとに1回だけ
	for (const auto& item : Inventory::Instance().GetRareItems())
	{
		std::cout << "次の周回に引き継ぎ：" << item << std::endl;
	}
	std::cout << "キーを押してタイトルへ" << std::endl;
}

void SceneED::Update(GameManager* manager, float deltaTime)
{
	if (manager->GetLastKey() == '\r')
	{
		manager->ChangeState(std::make_unique<SceneOP>());
		return;
	}
}

void SceneED::Exit()
{
	std::cout << "↓" << std::endl;
}