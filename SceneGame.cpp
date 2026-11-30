#include "SceneGame.h"
#include "SceneED.h"
#include "SceneOP.h"
#include "GameManager.h"

void SceneGame::Enter()
{
	std::cout << "ゲーム画面" << std::endl;
	std::cout << "キーを押してエンディングへ" << std::endl;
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
		manager->ChangeState(std::make_unique<SceneED>());
		return;
	}
}

void SceneGame::Exit()
{
	if(key=='\r')
		std::cout << "\nエンディング画面に移行" << std::endl;

	if (key == 'r'||key=='R')
		std::cout << "\nタイトル画面に戻る" << std::endl;
}