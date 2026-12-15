#include "SceneGame.h"
#include "SceneED.h"
#include "SceneOP.h"
#include "GameManager.h"
#include <cstdlib>

void SceneGame::Enter()
{
	key = 0;
	inChoose = false;
	inReturn = false;
	clearedStage = 0;
	//	すべての階を未クリアにする
	std::fill(std::begin(cleared), std::end(cleared), false);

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
	inChoose = false;
	inReturn = false;
	map.Draw();

	int floor = map.GetCurrentStage();

	// 3,6,9階で倒し済み → 敵は出ず、すぐショップ
	if (map.HasShopAfterBattle() && cleared[floor])
	{
		enemy.reset();
		map.EnterShop();
		std::cout << "ショップ：B = ポーション購入(10G) / N = 買わない" << std::endl;
		return;
	}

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
		int magicDamage = 10 + std::rand() % 11; // 10〜20のダメージ
		int actualDamage = enemy->TakeMagicDamage(magicDamage);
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

	//	リセット
	enemy.reset();
	//	今いる階を記録
	int floor = map.GetCurrentStage();
	//	これまでにクリアした階を更新
	clearedStage = (std::max)(clearedStage, floor);

	cleared[floor] = true;

	// ボスを倒した → エンディング
	if (map.IsLastStage())
	{
		manager->ChangeState(std::make_unique<SceneED>());
		return;
	}

	// 3,6,9階の戦闘後 → ショップ
	if (map.HasShopAfterBattle())
	{
		//----------------------------------------
		//	ショップの処理
		//---------------------------------------
		map.EnterShop();
		//	↓　何を買うか？の選択
		std::cout << "\n-----[ショップ]-------------------------\n" << std::endl;
		std::cout << "1 = ポーション(10G) |  2 = 攻撃のポーション(20G) | 3 = 防御のポーション(15G) | 4 = MPポーション" << std::endl;

		//	二行目に買わない選択しを置く・
		std::cout << "\nN = 買わない" << std::endl;
		//	プレイヤーの所持金を表示
		std::cout << "\n所持金: " << player.gold << "G" << std::endl;

		std::cout << "\n----------------------------------------\n" << std::endl;

		map.Draw();
		return;
		map.Draw();
		return;
	}

	// それ以外 → 選択メニュー
	ShowFloorMenu();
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
		//	↓ここのアイテム購入をswitch分にして管理
		
		if (key == 'n' || key == 'N')
		{
			std::cout << "\n何も買わずに出ました" << std::endl;
		}
		else
		{
			// 1〜4キー（Shift押下時の記号 ! " # $ も許可）
			int item = 0;
			switch (key)
			{
			case '1': case '!':  item = 1; break;
			case '2': case '"':  item = 2; break;
			case '3': case '#':  item = 3; break;
			case '4': case '$':  item = 4; break;
			default:
				return;   // 無効なキーはショップに留まる
			}

			// アイテム情報（名前・価格）
			const char* name = "";
			int         price = 0;

			switch (item)
			{
			case 1: name = "ポーション";   price = 10; break;
			case 2: name = "攻撃力アップポーション";   price = 20; break;
			case 3: name = "防御力アップポーション";   price = 15; break;
			case 4: name = "MPポーション"; price = 15; break;
			}

			if (player.gold < price)
			{
				std::cout << "\nお金が足りない！" << std::endl;
				return;   // ショップに留まる
			}
			player.gold -= price;

			// アイテムごとの効果
			switch (item)
			{
			case 1:
				player.potions++;
				std::cout << "\n" << name << "を購入しました！（所持:" << player.potions
					<< "個 / 残り" << player.gold << "G）" << std::endl;
				break;
			case 2:
				player.mppotions++;
				std::cout << "\n" << name << "を購入しました！（所持:" << player.mppotions
					<< "個 / 残り" << player.gold << "G）" << std::endl;
				break;
			case 3:
				player.attack ++;	
				std::cout << "\n" << name << "を購入しました！（攻撃力:" << player.attack
					<< " / 残り" << player.gold << "G）" << std::endl;
				break;
			case 4:
				player.defensepotions ++;
				std::cout << "\n" << name << "を購入しました！（防御力:" << player.defensepotions
					<< " / 残り" << player.gold << "G）" << std::endl;
				break;
			}
		}

		






		/*//if (key == 'b' || key == 'B')
		if (key == '1' || key == '!')
		//if(key =='1'|| key == '2' || key == '3' || key == '4')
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
		}*/

		map.ExitShop();
		ShowFloorMenu();
		return;
	}

	// 戻る階の選択中
	if (inReturn)
	{
		int cur = map.GetCurrentStage();
		if (key >= '1' && key < '0' + cur)      // 1 〜 cur-1
		{
			map.SetStage(key - '0');
			StartBattle();
		}
		else if (key == 'c' || key == 'C')
		{
			inReturn = false;
			ShowFloorMenu();
		}
		return;
	}

	// 戦闘後の選択中
	if (inChoose)
	{
		int cur = map.GetCurrentStage();
		if (key == 'n' || key == 'N')
		{
			map.NextStage();
			StartBattle();
		}
		else if (key == 's' || key == 'S')
		{
			StartBattle();                       // 同じ階をもう一度
		}
		else if ((key == 'b' || key == 'B') && cur >= 2)
		{
			inChoose = false;
			inReturn = true;
			std::cout << "\n戻る階を数字で選んでください (1〜" << cur - 1
				<< ") / C：キャンセル" << std::endl;
		}
		return;
	}

	// 戦闘中
	if (enemy)
	{
		BattleTurn(manager);
	}
}

void SceneGame::ShowFloorMenu()
{
	inChoose = true;	//	勝利後の選択肢を表示中
	int floor = map.GetCurrentStage();

	std::cout << "\n--- " << floor << "階クリア！ 選択" << std::endl;
	std::cout << "N：次の階へ進む" << std::endl;
	std::cout << "S：この階をもう一度周回する" << std::endl;
	if (floor >= 2)
		std::cout << "B：クリア済みの階に戻る" << std::endl;
}

void SceneGame::Exit()
{
	if (key == 'r'||key=='R')
		std::cout << "\nタイトル画面に戻る" << std::endl;
}