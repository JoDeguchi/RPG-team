#include "Magic.h"
#include <iostream>
#include <cstdlib> // rand

// Element の int 1つを倍率に変換する
//   0 -> 1.0 (等倍) / 1 -> 2.0 (弱点) / -1 -> 0.5 (耐性) / 2 -> 0.0 (無効)
static double rateFromValue(int value) {
    if (value == 1)  return 2.0;
    if (value == -1) return 0.5;
    if (value == 2)  return 0.0;
    return 1.0; // 0 やそれ以外は等倍
}

double getElementMultiplier(MagicElement attackElement, const Element& targetElement) {
    switch (attackElement) {
    case MagicElement::Fire:  return rateFromValue(targetElement.fire);
    case MagicElement::Water: return rateFromValue(targetElement.water);
    case MagicElement::Wind:  return rateFromValue(targetElement.wind);
    case MagicElement::None:
    default:                  return 1.0;
    }
}

Element makeElement(int fire, int water, int wind) {
    Element e;
    e.fire = fire;
    e.water = water;
    e.wind = wind;
    return e;
}

int calcMagicDamage(const Magic& magic, const Element& targetElement) {
    int base = magic.power + std::rand() % 10; // 0〜9のブレ
    double multiplier = getElementMultiplier(magic.element, targetElement);
    return static_cast<int>(base * multiplier);
}

int calcMagicHeal(const Magic& magic) {
    return magic.power + std::rand() % 6; // 0〜5のブレ
}

bool canCastMagic(int currentMp, const Magic& magic) {
    return currentMp >= magic.mpCost;
}

std::vector<Magic> getInitialMagics() {
    return {
        { "ファイア",   MagicElement::Fire,  10, 30, MagicKind::Attack, "敵1体に炎ダメージ" },
        { "ウォーター", MagicElement::Water, 12, 35, MagicKind::Attack, "敵1体に水ダメージ" },
        { "エアロ",     MagicElement::Wind,  15, 45, MagicKind::Attack, "敵1体に風ダメージ" },
        { "ヒール",     MagicElement::None,   8, 25, MagicKind::Heal,   "自分のHPを回復" },
    };
}

void showMagicList(const std::vector<Magic>& magics) {
    std::cout << "\n--- まほう ---\n";
    for (size_t i = 0; i < magics.size(); i++) {
        const auto& m = magics[i];
        std::cout << i + 1 << ": " << m.name
            << " (MP " << m.mpCost << ") - " << m.desc << "\n";
    }
    std::cout << "0: やめる\n> ";
}
