#include "Player.h"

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
{

}
    bool Character::IsAlive() const
{
    return hp > 0;
}
int Character::TakeDamage(int damage)
{
    int actual = (std::max)(0, damage - def);
    hp = (std::max)(0, hp - actual);
    return actual;
}

Player::Player(const std::string& name)
    : Character(name, 100, 12, 4, 30)
{

}
void Player::GainExp(int amount)
{
    exp += amount;
 //  レベルアップした時の処理
   while (exp >= level * 20)
 {
    exp -= level * 20;
    ++level;
    maxHp += 10;
    attack += 3;
    def += 2;
    hp = maxHp;
    mp = 30;
     // std::cout << "レベルアップ！ Lv." << level << "\n";
 }
}
