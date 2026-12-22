#include "SceneGame.h"
#include "SceneED.h"
#include "SceneOP.h"
#include "GameManager.h"
#include <cstdlib>

void SceneGame::Enter()
{
	key = 0;
	map.Init();					//	1Fからスタート
	player = Player("勇者");	// プレイヤーを初期化

	std::cout << "ゲームスタート！" << std::endl;
	std::cout << "Enter：次の階へ / R：タイトルへ / ESC：終了" 
		<< std::endl;

	//	バトル開始処理
	StartBattle();
}

// 階ごとの出現敵を決める（テーブルの添字）
const EnemyData& SceneGame::PickEnemy(int floor) const
{
	if (floor >= STAGE_MAX) return enemyTable[9];       // 魔王

	int idx;
	if (floor ==1)		idx = 0;			  // スライム
	else if (floor==2)	idx = 1;              // ゴブリン
	else if (floor == 3)	idx = 2;          // オーク
	else if (floor == 4)	idx = 3;          // ゴーレム
	else if (floor == 5)	idx = 4;          // スケルトン
	else if (floor == 6)	idx = 5;          // Amoung sus
	else if (floor == 7)	idx = 6;          // スケルトンキング
	else if (floor == 8)	idx = 7;          // オークキング
	else if (floor == 9)	idx = 8;          // ドラゴン
	else					idx = 9;          // 魔王

	return enemyTable[idx];
}

void SceneGame::StartBattle()
{
	map.Draw();
	enemy = std::make_unique<Enemy>(PickEnemy(map.GetCurrentStage()));
	std::cout << enemy->name << "が現れた！" << std::endl;
	ShowBattleStatus();
}

void SceneGame::ShowBattleStatus() const
{
	std::cout << "\n" << player.name << " Lv." << player.level
		<< "  HP:" << player.hp << "/" << player.maxHp
		<< "  ポーション:" << player.potions << "個"
		<< "  所持金:" << player.gold << "G" 
	    << "  MP:" << player.mp << std::endl;
	std::cout << enemy->name << "  HP:" << enemy->hp << std::endl;
	std::cout << "A：攻撃 / P：ポーション / M：魔法" << std::endl;
}

void SceneGame::BattleTurn(GameManager* manager)
{
	// --- プレイヤーのターン ---
	if (key == 'a' || key == 'A')
	{
		int dmg = enemy->TakeDamage(player.attack);
		std::cout << "\n" << player.name << "の攻撃！ "
			<< enemy->name << "に" << dmg << "ダメージ" << std::endl;
	}
	else if (key == 'p' || key == 'P')
	{
		if (!player.UsePotion())
		{
			std::cout << "\nポーションがない！" << std::endl;
			return;   // ターンは消費しない
		}
		std::cout << "\nポーションを使った！ HPが回復した" << std::endl;
	}
	else if (key == 'm' || key == 'M')
	{
		if(!player.UseMagic())
		{
			std::cout << "\nMPが足りない！" << std::endl;
			return;   // ターンは消費しない
		}
		//int magicDamage = 10 + std::rand() % 11; // 10〜20のダメージ
		int actualDamage = enemy->TakeMagicDamage(player.attack);
		std::cout << "\n魔法を使った！ " << enemy->name << "に" << actualDamage << "ダメージ" << std::endl;
	}
    else
	{
		return;   // 他のキーは無視
	}

	// 敵を倒した？
	if (!enemy->IsAlive())
	{
		OnBattleWin(manager);
		return;
	}

	// --- 敵のターン ---
	int dmg = player.TakeDamage(enemy->atk);
	std::cout << enemy->name << "の攻撃！ "
		<< player.name << "は" << dmg << "ダメージ受けた" << std::endl;

	// プレイヤーが倒れた？
	if (!player.IsAlive())
	{
		std::cout << "\nGAME OVER" << std::endl;
		manager->ChangeState(std::make_unique<SceneOP>());
		return;
	}

	ShowBattleStatus();
}

void SceneGame::OnBattleWin(GameManager* manager)
{
	std::cout << "\n" << enemy->name << "を倒した！" << std::endl;
	std::cout << enemy->exp << "EXPと" << 
		enemy->gold << "Gを手に入れた" << std::endl;

	int prevLevel = player.level;
	player.gold += enemy->gold;
	player.GainExp(enemy->exp);
	if (player.level > prevLevel)
		std::cout << "レベルアップ！ Lv." << player.level << std::endl;

	enemy.reset();

	// ボスを倒した → エンディング
	if (map.IsLastStage())
	{
		manager->ChangeState(std::make_unique<SceneED>());
		return;
	}

	// 3,6,9階の戦闘後 → ショップ
	if (map.HasShopAfterBattle())
	{
		map.EnterShop();
		std::cout << "\nショップ：B = ポーション購入(10G) / N = 買わない" << std::endl;
		map.Draw();
		return;
	}

	// それ以外は次の階の戦闘へ
	map.NextStage();
	StartBattle();
}

void SceneGame::Update(GameManager* manager, float deltaTime)
{
	key = manager->GetLastKey();

	// Rキーでタイトルへ
	if (key == 'r' || key == 'R')
	{
		manager->ChangeState(std::make_unique<SceneOP>());
		return;
	}

	// ショップ中
	if (map.IsInShop())
	{
		if (key == 'b' || key == 'B')
		{
			if (player.gold < 10)
			{
				std::cout << "\nお金が足りない！" << std::endl;
				return;   // ショップに留まる
			}
			player.gold -= 10;
			player.potions++;
			std::cout << "\nポーションを購入しました！（所持:" << player.potions
				<< "個 / 残り" << player.gold << "G）" << std::endl;
		}
		else if (key == 'n' || key == 'N')
		{
			std::cout << "\n何も買わずに出ました" << std::endl;
		}
		else
		{
			return;
		}

		map.ExitShop();
		map.NextStage();
		StartBattle();
		return;
	}

	// 戦闘中
	if (enemy)
	{
		BattleTurn(manager);
	}
}

void SceneGame::Exit()
{
	if (key == 'r'||key=='R')
		std::cout << "\nタイトル画面に戻る" << std::endl;
}