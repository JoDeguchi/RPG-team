#pragma once
#include <memory>
#include "GameState.h"
#include "Map.h"
#include "Player.h"
#include "Enemy.h"

class GameManager;

class SceneGame : public GameState
{
private:

	Map map;

	int key;

	//	プレイヤーのインスタンスを作成（名前は勇者）
	Player player{ "勇者" };
	//	敵の配列（コンテナ）
	std::unique_ptr<Enemy> enemy;

	//	戦闘開始
	void StartBattle();
	//	プレイヤーと敵のステート表示
	void ShowBattleStatus() const;
	//	バトルターン
	void BattleTurn(GameManager* manager);
	//	戦闘勝利時の処理
	void OnBattleWin(GameManager* manager);
	//	敵を階に配置
	const EnemyData& PickEnemy(int floor) const;


public:

	void Enter() override;
	void Update(GameManager* manager, float deltaTime) override;
	void Exit() override;

	const std::string GetName() const override
	{
		return "Game";
	}
};