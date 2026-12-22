#include "SceneGame.h"
#include "SceneED.h"
#include "SceneOP.h"
#include "GameManager.h"
#include <cstdlib>

namespace
{
	//	ショップアイテム一覧
	enum class ShopItemType {HpPotion,MpPotion,AtkUp,DefUp};

	//	アイテムは複数あるので構造体でデータをまとめる
	struct ShopItem
	{
		//	名前
		const char* name;
		//	値段
		int price;
		//	種類
		ShopItemType type;
	};


	// 階ごとの商品販売を分ける（9階は神殿（仮）なので空）
	std::vector<ShopItem> GetShopItems(int floor)
	{
		switch (floor)
		{
		case 3:
			//	3階にはHPとMPポーション販売
			return {
				{ "ポーション",   10, ShopItemType::HpPotion  },
				{ "MPポーション", 15, ShopItemType::MpPotion },
			};
		case 6:
			//	6階にはステータス系アップポーション販売
			return {
				{ "攻撃力アップポーション", 20, ShopItemType::AtkUp },
				{ "防御力アップポーション", 15, ShopItemType::DefUp },
			};
		default:
			return {};
		}
	}
}

//	初期化処理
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
	std::cout << "Enter：次の階へ / R：タイトルへ / ESC：終了" << std::endl;

	//	バトル開始処理
	StartBattle();
}



void SceneGame::StartBattle()
{
	inChoose = false;
	inReturn = false;

	//	現在の階を取得
	int floor = map.GetCurrentStage();

	// 3,6,9階で倒し済み → 敵は出ず、すぐショップ
	if (map.HasShopAfterBattle() && cleared[floor])
	{
		enemy.reset();
		map.EnterShop();	//	ショップを開く
		map.Draw();			//	文字を描画 
		ShowShop();
		return;
	}

	map.Draw();
	enemy = std::make_unique<Enemy>(PickEnemy(floor));
	std::cout << enemy->name << "が現れた！" << std::endl;
	ShowBattleStatus();
}

void SceneGame::ShowShop() const
{
	//	現在地取得
	int floor = map.GetCurrentStage();

	if (floor == 9)
	{
		std::cout << "\n-----[神殿]-----------------------------\n" << std::endl;
		std::cout << "（準備中）" << std::endl;
		std::cout << "\n何かキーを押すと神殿を出る" << std::endl;
		std::cout << "\n----------------------------------------\n" << std::endl;
		return;
	}

	const auto items = GetShopItems(floor);

	std::cout << "\n-----[ショップ]-------------------------\n" << std::endl;

	for (size_t i = 0; i < items.size(); ++i)
	{
		std::cout << (i + 1) << " = " << items[i].name
			<< "(" << items[i].price << "G)";
		if (i + 1 < items.size()) std::cout << " | ";
	}
	std::cout << std::endl;
	std::cout << "\n 1 から" << items.size() << "以外のキー = ショップを出る" << std::endl;
	std::cout << "\n所持金: " << player.gold << "G"
		<< "  HP:" << player.hp << "/" << player.maxHp
		<< "  MP:" << player.mp
		<< "  攻撃:" << player.attack
		<< "  防御:" << player.def << std::endl;

	std::cout << "\n----------------------------------------\n" << std::endl;
}

const EnemyData& SceneGame::PickEnemy(int floor) const
{
	//	ステージ10までの敵
	if (floor >= STAGE_MAX) return enemyTable[9];

	int idx;
	if (floor == 1)		idx = 0;			  // スライム
	else if (floor == 2)	idx = 1;              // ゴブリン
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

void SceneGame::ShowBattleStatus() const
{
	//	プレイヤーのレベルとアイテムと所持金とMP
	std::cout << "\n" << player.name << " Lv." << player.level
		<< "  HP:" << player.hp << "/" << player.maxHp
		<< "  アイテム:" << player.potions << "個"
		<< "  所持金:" << player.gold << "G" 
	    << "  MP:" << player.mp << std::endl;

	//	敵の名前と残りHP
		<< "  ポーション:" << player.potions << "個"
		<< "  所持金:" << player.gold << "G"
		<< "  MP:" << player.mp
		<< "  チケット:" << ticketCount << "枚" << std::endl;
	std::cout << enemy->name << "  HP:" << enemy->hp << std::endl;

	//	プレイヤーの行動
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

	// Rキーでタイトルへもどる
	if (key == 'r' || key == 'R')
	{
		manager->ChangeState(std::make_unique<SceneOP>());
		return;
	}


	// ショップ・神殿中
	// ショップ中
	if (map.IsInShop())
	{
		if (key == 0) return;   // キー入力なしなら何もしない

		const auto items = GetShopItems(map.GetCurrentStage());

		// 1,2キーで操作
		int index = -1;
		switch (key)
		{
		case '1': case '!':  index = 0; break;
		case '2': case '"':  index = 1; break;
		default: break;
		}

		// 商品に対応しないキー → ショップを出る
		if (index < 0 || index >= static_cast<int>(items.size()))
		// 9階のチケットショップには4番がない
		if (map.GetCurrentStage() == 9 && item == 4) item = 0;

		// 1〜4以外のキー → ショップを出る
		if (item == 0)
		{
			std::cout << "\n外に出ました" << std::endl;
			map.ExitShop();
			ShowFloorMenu();
			return;
		}

		//	短縮
		const ShopItem& item = items[index];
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


		if (player.gold < item.price)
		{
			std::cout << "\nお金が足りない！" << std::endl;
			ShowShop();
			return;
		}

		//	これ多分消す予定
		const int MP_MAX = 30;

		//	これまた消す予定
		// MPが満タンなら、お金を払う前に断る
		if (item.type == ShopItemType::MpPotion && player.mp >= MP_MAX)
		{
			std::cout << "\nMPは満タンです" << std::endl;
			ShowShop();
			return;
		}

		//	買った分お金減らす
		player.gold -= item.price;


		//	買ったとたんすぐに攻撃力とかが反映されているので修正必須
		switch (item.type)
		{
		case ShopItemType::HpPotion:
			player.potions++;
			std::cout << "\n" << item.name << "を購入しました！（所持:" << player.potions
				<< "個 / 残り" << player.gold << "G）" << std::endl;
			break;
		case ShopItemType::MpPotion:
			player.mp = (std::min)(MP_MAX, player.mp + 15);
			std::cout << "\n" << item.name << "を購入しました！（MP:" << player.mp
				<< " / 残り" << player.gold << "G）" << std::endl;
			break;
		case ShopItemType::AtkUp:
			player.attack += 3;
			std::cout << "\n" << item.name << "を購入しました！（攻撃力:" << player.attack
				<< " / 残り" << player.gold << "G）" << std::endl;
			break;
		case ShopItemType::DefUp:
			player.def += 3;
			std::cout << "\n" << item.name << "を購入しました！（防御力:" << player.def
				<< " / 残り" << player.gold << "G）" << std::endl;
			break;
		}

		ShowShop();   // 購入後もショップを表示し続ける
		return;
	}

	// 戻る階の選択中
	if (inReturn)
	{
		//	現在地取得
		int current = map.GetCurrentStage();
		if (key >= '1' && key < '0' + current)    
		{
			map.SetStage(key - '0');
			StartBattle();
		}
		//	Cキーでキャンセル
		else if (key == 'c' || key == 'C')
		{
			inReturn = false;
			//	もう一度選択肢表示
			ShowFloorMenu();
		}
		return;
	}

	// 戦闘後の選択中
	if (inChoose)
	{
		int current = map.GetCurrentStage();
		//	Nを押したら次の階
		if (key == 'n' || key == 'N')
		{
			map.NextStage();
			StartBattle();
		}
		//	Sを押したらこの階もう一度
		else if (key == 's' || key == 'S')
		{
			StartBattle();                       // 同じ階をもう一度
		}
		//	Bを押したら戻る
		else if ((key == 'b' || key == 'B') && current >= 2)
		{
			inChoose = false;
			inReturn = true;
			std::cout << "\n戻る階を数字で選んでください (1 から" << current - 1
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
	//	勝利後の選択肢を表示オン
	inChoose = true;	
	//	現在地取得
	int floor = map.GetCurrentStage();

	std::cout << "\n--- " << floor << "階クリア！ 選択" << std::endl;

	std::cout << "N：次の階へ進む" << std::endl;

	std::cout << "S：この階をもう一度周回する" << std::endl;
	//	2階以上は戻れるように
	if (floor >= 2)
		std::cout << "B：クリア済みの階に戻る" << std::endl;
}



void SceneGame::Exit()
{
	if (key == 'r' || key == 'R')
		std::cout << "\nタイトル画面に戻る" << std::endl;
}