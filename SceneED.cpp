#include "SceneED.h"
#include "SceneOP.h"
#include "GameManager.h"

void SceneED::Enter()
{
	std::cout << "勝利！！" << std::endl;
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