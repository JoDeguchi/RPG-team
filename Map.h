#pragma once

#define STAGE_MAX 10	//	ステージ10Fまで

//	ステージ種類
enum class Stage
{
	None,
	Battle,			//	戦闘
	Shop,			//	ショップ
	BossBattle,		//	ボス戦
	Temple,			//	神殿
	
};

/// <summary>
/// マップ（ステージ）クラス
/// </summary>
class Map
{
private:
	//	今いるステージ番号
	int currentStage = 0;	
	//	戦闘後のショップにいるか（３F、６F）
	bool inShop = false;	

public:

	//	初期設定
	void Init();		
	//	次のステージへ進む
	bool NextStage();		
	//	階の種類（3,6=戦闘後ショップ,9=神殿,10=ボス,それ以外=戦闘）
	Stage GetStageType();
	//	この階の戦闘後にショップが今あるかどうか
	bool HasShopAfterBattle() const;  
	//	現在地が戦闘かショップかボスかを文字として表示する
	void Draw();

	//----------------------------------------------
	//	ゲッター、セッター関数↓

	//	今どこのステージにいるか取得
	int GetCurrentStage() const { return currentStage; }

	//	最後のステージかどうか
	bool IsLastStage() const { return currentStage >= STAGE_MAX; }
	//	ショップにいたらtrueを返す
	bool IsInShop() const { return inShop; }

	//	ステージを直接指定する（周回・戻る用）
	void SetStage(int stage) { currentStage = stage; }
	//	ショップに入る
	void EnterShop() { inShop = true; }
	//	ショップから出る
	void ExitShop()	 { inShop = false; }




};