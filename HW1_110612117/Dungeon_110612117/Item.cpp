#include "Item.h"


Item::Item() :Object(){

}

Item::Item(string name, string tag, string rollClass,int health, int mana, int attack, int defense, int gold)
	:Object(name,tag,rollClass) {
	this->health = health;
	this->mana = mana;
	this->attack = attack;
	this->defense = defense;
	this->gold = gold;
}

bool Item::triggerEvent(Object* o) {
	Player* player = dynamic_cast<Player*>(o);
	player->addItem(*this);
	player->getCurrentRoom()->popObject(this);
	return true;
}

int Item::getHealth() {
	return this->health;
}

int Item::getMana() {
	return this->mana;
}

int Item::getAttack() {
	return this->attack;
}

int Item::getDefense() {
	return this->defense;
}

int Item::getGold() {
	return this->gold;
}

void Item::setHealth(int health) {
	this->health = health;
}

void Item::setMana(int mana) {
	this->mana = mana;
}

void Item::setAttack(int attack) {
	this->attack = attack;
}

void Item::setDefense(int defense) {
	this->attack = attack;
}

void Item::setGold(int gold) {
	this->gold = gold;
}