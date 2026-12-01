#include "SceneGame.h"
#include "SceneED.h"
#include "SceneOP.h"
#include "GameManager.h"

void SceneGame::Enter()
{
	key = 0;
	map.Init();		//	1Fからスタート

	std::cout << "ゲーム画面" << std::endl;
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

	if (key == '\r')
	{
		//	10Fでさらに Enter → エンディング（本来はボス撃破時に遷移）
		if (map.IsLastStage())
		{
			manager->ChangeState(std::make_unique<SceneED>());
			return;
		}

		map.NextStage();
		map.Draw();
	}
}

void SceneGame::Exit()
{
	if(key=='\r')
		std::cout << "\nエンディング画面に移行" << std::endl;

	if (key == 'r'||key=='R')
		std::cout << "\nタイトル画面に戻る" << std::endl;
}