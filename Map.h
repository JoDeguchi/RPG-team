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

public:

	//	初期化
	void Init();		
	//	次のステージへ進む
	bool NextStage();	
	//	描画
	void Draw() ;		

	//	階の種類（3,6,9=ショップ,10=ボス,それ以外=戦闘）
	Stage GetStageType();

	//	今どこのステージにいるか取得
	int GetCurrentStage() const { return currentStage; }
	//	最後のステージかどうか
	bool IsLastStage() const { return currentStage >= STAGE_MAX; }
};