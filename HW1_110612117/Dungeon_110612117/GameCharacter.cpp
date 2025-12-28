#include "GameCharacter.h"

GameCharacter::GameCharacter():Object(){

}

GameCharacter::GameCharacter(string name, string tag, string rollClass,
	int maxHealth, int maxMana, int attack, int defense)
	:Object(name, tag, rollClass) {
	this->maxHealth = maxHealth;
	this->currentHealth = maxHealth;
	this->maxMana = maxMana;
	this->currentMana = maxMana;
	this->attack = attack;
	this->defense = defense;
}

void GameCharacter::updateStates(int health, int mana, int attack, int defense) {
	setCurrentHealth(getCurrentHealth() + health);
	if (getCurrentHealth() > getMaxHealth()) {
		setMaxHealth(getCurrentHealth());
	}
	setCurrentMana(getCurrentMana() + mana);
	if (getCurrentMana() > getMaxMana()) {
		setMaxMana(getCurrentMana());
	}
	setAttack(getAttack() + attack);
	setDefense(getDefense() + defense);
}

bool GameCharacter::checkIsDead() {
	if (this->currentHealth <= 0) {
		return true;
	}
	return false;
}

int GameCharacter::takeDamage(int damage) {
	if (damage - defense > 0) {
		this->currentHealth -= (damage - defense);
		return (damage - defense);
	}
	else
	{
		return 0;
	}
}

void GameCharacter::setAttack(int attack) {
	this->attack = attack;
}

void GameCharacter::setDefense(int defense) {
	this->defense = defense;
}

void GameCharacter::setCurrentHealth(int currentHealth) {
	this->currentHealth = currentHealth;
}

void GameCharacter::setMaxHealth(int maxHealth) {
	this->maxHealth = maxHealth;
}

void GameCharacter::setCurrentMana(int currentMana) {
	this->currentMana = currentMana;
}

void GameCharacter::setMaxMana(int maxMana) {
	this->maxMana = maxMana;
}



int GameCharacter::getAttack() {
	return this->attack;
}

int GameCharacter::getDefense() {
	return this->defense;
}



int GameCharacter::getMaxHealth() {
	return this->maxHealth;
}

int GameCharacter::getCurrentHealth() {
	return this->currentHealth;
}

int GameCharacter::getMaxMana() {
	return this->maxMana;
}

int GameCharacter::getCurrentMana() {
	return this->currentMana;
}
