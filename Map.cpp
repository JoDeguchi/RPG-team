#include "Map.h"
#include <iostream>

void Map::Init()
{
	//	ステージ１Fから開始
	currentStage = 1;
	inShop = false;	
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
			std::cout << "ショップ" << std::endl;
			break;
		case Stage::BossBattle:
			std::cout << "ボス戦" << std::endl;
			break;
		case Stage::Temple:
			std::cout << "神殿" << std::endl;
	}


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
	// ショップ階ならショップ
	if (inShop) { return Stage::Shop; }
	//	9階なら神殿
	else if (currentStage == 9) { return Stage::Temple; }
	//	10階ならボス戦
	else if (currentStage == STAGE_MAX) { return Stage::BossBattle; }
	//	通常バトル	
	else { return Stage::Battle; }

}

bool Map::HasShopAfterBattle() const
{
	//	３Fと６Fが戦闘後にショップ
	return (currentStage == 3 || currentStage == 6);
}

