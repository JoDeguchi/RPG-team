#include "SceneGame.h"
#include "SceneED.h"
#include "SceneOP.h"
#include "GameManager.h"

void SceneGame::Enter()
{
	key = 0;
	map.Init();		//	1Fからスタート

	std::cout << "ゲームスタート！" << std::endl;
	std::cout << "Enter：次の階へ / R：タイトルへ / ESC：終了" << std::endl;
	map.Draw();
}


void SceneGame::Update(GameManager* manager, float deltaTime)
{
	key = manager->GetLastKey();

	//	Rキーでタイトル画面へ
	if (key == 'r' || key == 'R')
	{
		manager->ChangeState(std::make_unique<SceneOP>());
		return;
	}

	// ショップ中 
	if (map.IsInShop())
	{
		// ここで所持金を減らす・アイテムを渡す
		if (key == 'b' || key == 'B')
		{
			std::cout << "\nアイテムを購入しました！" << std::endl;
		}
		else if (key == 'n' || key == 'N')
		{
			std::cout << "\n何も買わずに出ました" << std::endl;
		}
		else
		{
			return;   
		}

		// ショップを出て次の階へ
		map.ExitShop();
		map.NextStage();
		map.Draw();
		return;
	}


	if (key == '\r')
	{
		//	10Fでさらに Enter → エンディング（本来はボス撃破時に遷移）
		if (map.IsLastStage())
		{
			manager->ChangeState(std::make_unique<SceneED>());
			return;
		}

		// 3,6,9階の戦闘が終わった → ショップへ
		if (map.HasShopAfterBattle())
		{
			map.EnterShop();
			std::cout << "\nショップ：B = 購入 / N = 買わない" << std::endl;
			map.Draw();
			return;
		}

		//	上記に該当しない場合、次の階へ進む
		map.NextStage();
		map.Draw();
	}
}

void SceneGame::Exit()
{
	if(key=='\r')
		std::cout << "↓" << std::endl;

	if (key == 'r'||key=='R')
		std::cout << "\nタイトル画面に戻る" << std::endl;
}