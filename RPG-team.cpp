#include "conio.h"
#include <cstdlib>
#include "GameManager.h"
#include "SceneOP.h"





int main()
{
	//	シングルトンパターンを使用してGameManagerのインスタンスを取得
	GameManager::GetInstance().ChangeState(std::make_unique<SceneOP>());

	while (GameManager::GetInstance().IsRunning())
	{
		GameManager::GetInstance().Update(1.0f);
		std::this_thread::sleep_for(std::chrono::milliseconds(16));
	}
	return 0;
}



