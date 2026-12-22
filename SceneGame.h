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

	//	キーボードなにを押すかのための変数
	int key;

	//	勝利後→行先を選ぶんでいるか
	bool inChoose = false;	
	//	戻る階にいくか
	bool inReturn = false;
	//　これまでにクリアした階
	int clearedStage = 0;

	//	プレイヤーのインスタンスを作成（名前は勇者）
	Player player{ "勇者" };

	//	敵の配列（コンテナ）
	std::unique_ptr<Enemy> enemy;

	//	戦闘開始
	void StartBattle();

	//	プレイヤーと敵のステータス表示
	void ShowBattleStatus() const;

	//	バトルターン 
	void BattleTurn(GameManager* manager);

	//	戦闘勝利時の処理
	void OnBattleWin(GameManager* manager);

	//	様々な敵を階にそれぞれ配置させる
	const EnemyData& PickEnemy(int floor) const;

	// 勝利後の選択肢を表示
	void ShowFloorMenu();         

	//	各階の敵を倒したかどうか
	bool cleared[STAGE_MAX + 1] = {};

	// ショップのメニュー表示
	void ShowShop() const;

public:

	void Enter() override;
	void Update(GameManager* manager, float deltaTime) override;
	void Exit() override;

	const std::string GetName() const override
	{
		return "Game";
	}
};