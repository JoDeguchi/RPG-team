#include "SceneOP.h"
#include "SceneGame.h"
#include "GameManager.h"

void SceneOP::Enter()
{
	std::cout << "タイトル画面" << std::endl;
	std::cout << "キーを押してゲーム画面へ" << std::endl;
}

void SceneOP::Update(GameManager* manager, float deltaTime)
{
	if (manager->GetLastKey() == '\r')	// Enter
	{
		manager->ChangeState(std::make_unique<SceneGame>());
		return;
	}

}

void SceneOP::Exit()
{
	std::cout << "\nゲーム画面に移行" << std::endl;
}

