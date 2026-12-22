#pragma once

#define STAGE_MAX 10	//	ステージ10Fまで

enum class Stage
{
	None,
	Battle,
	Shop,
	BossBattle,
};

/// <summary>
/// マップ（ステージ）クラス
/// </summary>
class Map
{
private:
	//	今いるステージ番号
	int currentStage = 0;	
	//	戦闘後のショップにいるか（３F、６F、９F）
	bool inShop = false;	

public:

	//	初期化
	void Init();		
	//	次のステージへ進む
	bool NextStage();		
	//	階の種類（3,6,9=戦闘後ショップ,10=ボス,それ以外=戦闘）
	Stage GetStageType();
	//	今どこのステージにいるか取得
	int GetCurrentStage() const { return currentStage; }
	//	ステージを直接指定する（周回・戻る用）
	void SetStage(int stage) { currentStage = stage; }

	//	最後のステージかどうか
	bool IsLastStage() const { return currentStage >= STAGE_MAX; }

	//	この階の戦闘後にショップがいるかどうか
	bool HasShopAfterBattle() const;  
	//	ショップにいたらtrueを返す
	bool IsInShop() const { return inShop; }


	//	別のクラスでも使えるよう変数を関数に入れる
	void EnterShop() { inShop = true; }
	void ExitShop()	 { inShop = false; }


	//	現在地が戦闘かショップかボスかを文字として表示する
	void Draw();

};