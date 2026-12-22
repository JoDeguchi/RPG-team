#include "Map.h"
#include <iostream>

void Map::Init()
{
	//	ステージ１Fから開始
	currentStage =1 ;
	inShop = false;	
}

bool Map::NextStage()
{
	//	最後のステージなら進めない
	if (IsLastStage())
	{
		return false;
	}
	//	ステージを進める
	currentStage++;

	return true;
}

Stage Map::GetStageType()
{
	//	ステージによって、戦闘かショップかボス戦かを返す
	// ショップ中ならショップ
	if (inShop)
		return Stage::Shop;

	if (currentStage == STAGE_MAX)
		return Stage::BossBattle;

	return Stage::Battle;
}	

// 3, 6, 9階の戦闘後にショップ
bool Map::HasShopAfterBattle() const
{
	return (currentStage == 3 || currentStage == 6 || currentStage == 9);
}

void Map::Draw()
{
	std::cout << "\n現在のステージ: " << currentStage <<"F" <<std::endl;

	//	ステージタイプの表示
	switch (GetStageType())
	{
		case Stage::Battle:
			std::cout << "戦闘" << std::endl;
			break;
		case Stage::Shop:
			if (currentStage == 9)
			{
				std::cout << "神殿" << std::endl;
			}
			else
			{
				std::cout << "ショップ" << std::endl;
			}
			
			break;
		case Stage::BossBattle:
			std::cout << "ボス戦" << std::endl;
			break;
	}
}

