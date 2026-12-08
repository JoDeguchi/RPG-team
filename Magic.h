#pragma once

#include <string>
#include <vector>

#include "Element.h" 

// 魔法の属性（火 / 水 / 風 / 無属性）
enum class MagicElement {
	None, // 無属性（ヒールなど）
	Fire, // 火
	Water, // 水
	Wind // 風
};

// 魔法の種類
enum class MagicKind {
	Attack, // 攻撃魔法
	Heal // 回復魔法
};

// 魔法1つ分のデータ
struct Magic {
	std::string name; // 魔法名（例: ファイア）
	MagicElement element; // 魔法の属性
	int mpCost; // 消費MP
	int power; // 威力 / 回復量
	MagicKind kind; // 攻撃 / 回復
	std::string desc; // 説明文
};

// ------------------------------------------------------------
// 属性相性
// ------------------------------------------------------------
// 魔法の属性と、対象が持つ Element（耐性テーブル）から倍率を返す
// 2.0: 弱点
// 1.0: 等倍
// 0.5: 耐性
// 0.0: 無効
double getElementMultiplier(MagicElement attackElement, const Element& targetElement);

Element makeElement(int fire, int water, int wind);

// ------------------------------------------------------------
// ダメージ / 回復量の計算（乱数つき）
// ------------------------------------------------------------
// 攻撃魔法: power + 乱数(0〜9) に属性倍率をかける
int calcMagicDamage(const Magic& magic, const Element& targetElement);

// 回復魔法: power + 乱数(0〜5)
int calcMagicHeal(const Magic& magic);

// ------------------------------------------------------------
// MPチェック
// ------------------------------------------------------------
bool canCastMagic(int currentMp, const Magic& magic);

// ------------------------------------------------------------
// 初期魔法リスト
// ------------------------------------------------------------
std::vector<Magic> getInitialMagics();

// ------------------------------------------------------------
// 表示用
// ------------------------------------------------------------
void showMagicList(const std::vector<Magic>& magics);
