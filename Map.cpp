#include "Map.h"
#include <iostream>

void Map::Init()
{
	currentStage = 1;
}

bool Map::NextStage()
{
	if (IsLastStage())
	{
		return false;
	}
	currentStage++;
	return true;
}

Stage Map::GetStageType()
{
	//	ステージによって、戦闘かショップかボス戦かを返す
	if(currentStage==STAGE_MAX) 
		return Stage::BossBattle;

	else if (currentStage % 3 == 0)
		return Stage::Shop;

	else
		return Stage::Battle;
}	

void Map::Draw()
{
	std::cout << "現在のステージ: " << currentStage <<"F" <<std::endl;

	//	ステージタイプの表示
	switch (GetStageType())
	{
		case Stage::Battle:
			std::cout << "ステージタイプ: 戦闘" << std::endl;
			break;
		case Stage::Shop:
			std::cout << "ステージタイプ: 戦闘後ショップ" << std::endl;
			break;
		case Stage::BossBattle:
			std::cout << "ステージタイプ: ボス戦" << std::endl;
			break;
	}
}

