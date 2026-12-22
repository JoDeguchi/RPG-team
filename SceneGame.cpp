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
	ticketCount = 0;			// チケットを初期化
	// 引き継いだアイテムの効果を反映
	for (const auto& item : Inventory::Instance().GetItems())
	{
		if (item == "神秘の薬草")        player.potions++;
		else if (item == "力の源")   player.attack += 2;
		else if (item == "鋼の盾") player.def += 2;
	}
	if (Inventory::Instance().HasRare("幸運の剣"))
	{
		player.attack += 10;
	}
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
	if (floor == 1)			idx = 0;          // スライム
	else if (floor == 2)	idx = 1;          // ゴブリン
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

	int floor = map.GetCurrentStage();

	// 3,6,9階で倒し済み → 敵は出ず、すぐショップ
	if (map.HasShopAfterBattle() && cleared[floor])
	{
		enemy.reset();
		map.EnterShop();   // Draw より先に呼ぶ(「ショップ」と表示させるため)
		map.Draw();
		ShowShop();
		return;
	}

	map.Draw();
	enemy = std::make_unique<Enemy>(PickEnemy(floor));
	std::cout << enemy->name << "が現れた！" << std::endl;
	ShowBattleStatus();
}

void SceneGame::ShowBattleStatus() const
{
	std::cout << "\n" << player.name << " Lv." << player.level
		<< "  HP:" << player.hp << "/" << player.maxHp
		<< "  ポーション:" << player.potions << "個"
		<< "  所持金:" << player.gold << "G"
		<< "  MP:" << player.mp
		<< "  チケット:" << ticketCount << "枚" << std::endl;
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
		if (!player.UseMagic())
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

	//敵の特殊攻撃の確率を設定（例: 20%の確率で特殊攻撃）
	if (std::rand() % 100 < 20) // 20%の確率
	{
		int specialDmg = enemy->EnemySpecialAttack();
		dmg = player.TakeDamage(specialDmg);
		std::cout << enemy->name << "の特殊攻撃！ "
			<< player.name << "は" << dmg << "ダメージ受けた" << std::endl;
	}else
	{
		// 通常攻撃
		std::cout << enemy->name << "の攻撃！ "
			<< player.name << "は" << dmg << "ダメージ受けた" << std::endl;
	}
	
	//	敵のターン(魔王の専用)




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

	//	確率でチケットを入手
	if (enemy->DropTicket())
	{
		ticketCount++;
		std::cout << "チケットを手に入れた！（所持:" << ticketCount << "枚）" << std::endl;
	}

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
		map.EnterShop();
		map.Draw();
		ShowShop();
		return;
	}

	// それ以外 → 選択メニュー
	ShowFloorMenu();
}

void SceneGame::ShowShop() const
{
	// 9階はチケットショップ
	if (map.GetCurrentStage() == 9)
	{
		std::cout << "\n-----[チケットショップ]-----------------\n" << std::endl;
		int no = 1;
		for (const auto& item : ticketItems)
			std::cout << no++ << " = " << item.name << "(" << item.price << "枚)" << std::endl;
		std::cout << "\n1〜3以外のキー = ショップを出る" << std::endl;
		std::cout << "\n所持チケット: " << ticketCount << "枚" << std::endl;
		std::cout << "\n----------------------------------------\n" << std::endl;
		return;
	}

	std::cout << "\n-----[ショップ]-------------------------\n" << std::endl;
	std::cout << "1 = ポーション(10G) | 2 = 攻撃力アップ +3(20G) | 3 = 防御力アップ +3(15G) | 4 = MP回復 +15(15G)" << std::endl;
	std::cout << "\n1から4以外のキー = ショップを出る" << std::endl;
	std::cout << "\n所持金: " << player.gold << "G"
		<< "  攻撃:" << player.attack
		<< "  防御:" << player.def
		<< "  MP:" << player.mp << std::endl;
	std::cout << "\n----------------------------------------\n" << std::endl;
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
		if (key == 0) return;   // キー入力なしなら何もしない

		// 1〜4キー（Shift押下時の記号 ! " # $ も許可）
		int item = 0;
		switch (key)
		{
		case '1': case '!':  item = 1; break;
		case '2': case '"':  item = 2; break;
		case '3': case '#':  item = 3; break;
		case '4': case '$':  item = 4; break;
		default:             item = 0; break;   // それ以外 → ショップを出る
		}

		// 9階のチケットショップには4番がない
		if (map.GetCurrentStage() == 9 && item == 4) item = 0;

		// 1〜4以外のキー → ショップを出る
		if (item == 0)
		{
			std::cout << "\nショップを出ました" << std::endl;
			map.ExitShop();
			ShowFloorMenu();
			return;
		}

		// 9階：チケットで交換
		if (map.GetCurrentStage() == 9)
		{
			const TicketItem& t = ticketItems[item - 1];
			if (ticketCount < t.price)
			{
				std::cout << "\nチケットが足りない！" << std::endl;
			}
			else
			{
				ticketCount -= t.price;
				player.attack += t.atk;
				player.def += t.def;
				player.maxHp += t.hp;
				player.hp += t.hp;
				std::cout << "\n" << t.name << "を手に入れた！" << std::endl;
			}
			ShowShop();
			return;
		}

		// アイテム情報（名前・価格）
		const char* name = "";
		int         price = 0;
		switch (item)
		{
		case 1: name = "ポーション";             price = 10; break;
		case 2: name = "攻撃力アップポーション"; price = 20; break;
		case 3: name = "防御力アップポーション"; price = 15; break;
		case 4: name = "MPポーション";           price = 15; break;
		}

		const int MP_MAX = 30;   // レベルアップ時の mp = 30 と同じ値

		if (player.gold < price)
		{
			std::cout << "\nお金が足りない！" << std::endl;
			ShowShop();
			return;   // ショップに留まる
		}

		// MPが満タンなら、お金を払う前に断る
		if (item == 4 && player.mp >= MP_MAX)
		{
			std::cout << "\nMPは満タンです" << std::endl;
			ShowShop();
			return;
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
			player.attack += 3;
			std::cout << "\n" << name << "を購入しました！（攻撃力:" << player.attack
				<< " / 残り" << player.gold << "G）" << std::endl;
			break;
		case 3:
			player.def += 3;
			std::cout << "\n" << name << "を購入しました！（防御力:" << player.def
				<< " / 残り" << player.gold << "G）" << std::endl;
			break;
		case 4:
			player.mp = (std::min)(MP_MAX, player.mp + 15);
			std::cout << "\n" << name << "を購入しました！（MP:" << player.mp
				<< " / 残り" << player.gold << "G）" << std::endl;
			break;
		}

		ShowShop();   // 購入後もショップを表示し続ける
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
	if (key == 'r' || key == 'R')
		std::cout << "\nタイトル画面に戻る" << std::endl;
}