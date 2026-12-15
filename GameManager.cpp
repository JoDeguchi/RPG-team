#include "GameManager.h"

void GameManager::ChangeState(std::unique_ptr<GameState> newState)
{
	if (currentState)
	{
		currentState->Exit();
	}

	currentState = std::move(newState);
	
	if (currentState)
	{
		currentState->Enter();
	}
}


void GameManager::Update(float deltaTime)
{
	// ESCで終了
	if (_kbhit())
	{
		int key = _getch();
		if (key == 27)		// ESCキー
		{
			Quit();
			return;
		}
		
		lastKey = key;
	}

	gametime += deltaTime;
	if (currentState)
	{
		currentState->Update(this, deltaTime);
	}
	lastKey = 0;
}