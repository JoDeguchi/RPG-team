#include "Player.h"

//  プレイヤーのステータスの初期値
Character::Character(
 
    const std::string & n,
    int maxHpValue,
    int attackValue,
    int defValue,
    int mpValue)
    : name(n),
    maxHp(maxHpValue),
    hp(maxHpValue),
    attack(attackValue),
    def(defValue),
    mp(mpValue)
    
{}

//  プレイヤーが生きているかどうか
    bool Character::IsAlive() const
{
    return hp > 0;
}

//  プレイヤーがダメージを受ける時の処理
int Character::TakeDamage(int damage)
{

    int actual = (std::max)(1, damage - def);
    hp = (std::max)(0, hp - actual);
    return actual;
}
int Character::TakeMagicDamage(int damage)
{
    int actual = (std::max)(1, damage - def / 2);
    hp = (std::max)(0, hp - actual);
    return actual;
}

//  プレイヤーのコンストラクタ
Player::Player(const std::string& name)
    : Character(name, 50, 5, 5, 30)
{

}

//  プレイヤーが経験値を取得したときの処理
void Player::GainExp(int amount)
{
    exp += amount;
 //  レベルアップした時の処理
   while (exp >= level * 20)
 {
    exp -= level * 20;
    ++level;
    maxHp += 10;
    attack += 5;
    def += 5;
    hp = maxHp;
    mp = 30;
     // std::cout << "レベルアップ！ Lv." << level << "\n";
 }
}


//  ポーションを使った時の処理
bool Player::UsePotion()
{
	//  ポーションがない場合は使用できない
    if (potions <= 0) return false;
	//  ポーションを使用したら減らす
    --potions;
    hp = (std::min)(maxHp, hp + 40);
    return true;
}
bool Player::UseMagic()
{

    if (mp < 5) return false;
    mp -= 5;
    return true;
}
