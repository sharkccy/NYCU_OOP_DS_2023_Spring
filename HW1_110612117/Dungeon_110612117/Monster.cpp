#include "Monster.h"

Monster::Monster() {

}

Monster::Monster(string name, string rollClass,
	int health, int mana, int attack, int defense, int gold, vector<Item> inventory)
	:GameCharacter(name, "Monster", rollClass, health, mana, attack, defense) {
	setGold(gold);
	setInventory(inventory);
}

bool Monster::triggerEvent(Object* o) {
	Player* player = dynamic_cast<Player*>(o);
	int skillAttack = 0;
	if (player->getCurrentMana() >= 50) {
		do
		{
			cout << "0. Normal Attack!" << endl;
			cout << "1. Skill Attack" << endl;
			cin >> skillAttack;
		} while (skillAttack != 1 && skillAttack != 0);
	}
	if ((player->getRollClass() == "fire" && getRollClass() == "grass") ||
		(player->getRollClass() == "water" && getRollClass() == "fire") ||
		(player->getRollClass() == "grass" && getRollClass() == "water")) {
		if (skillAttack) {
			cout << "You use skill to attack the monster!" << endl;
			player->setCurrentMana(player->getCurrentMana() - 50);
			cout << "The monster loses " << takeDamage(2 * player->getAttack() + (getDefense() / 2)) << " health." << endl;
		}
		else {
			cout << "You attack the monster!" << endl;
			cout << "The monster loses " << takeDamage(2 * player->getAttack()) << " health." << endl;
		}
	}
	else {
		if (skillAttack) {
			cout << "You use skill to attack the monster!" << endl;
			player->setCurrentMana(player->getCurrentMana() - 50);
			cout << "The monster loses " << takeDamage(player->getAttack() + (getDefense() / 2)) << " health." << endl;
		}
		else {
			cout << "You attack the monster!" << endl;
			cout << "The monster loses " << takeDamage(player->getAttack()) << " health." << endl;
		}
	}

	if (getCurrentHealth() > 0) {
		cout << getName() <<" fight back! " << endl;
		if ((player->getRollClass() == "fire" && getRollClass() == "water") ||
			(player->getRollClass() == "water" && getRollClass() == "grass") ||
			(player->getRollClass() == "grass" && getRollClass() == "fire")) {
			cout << "You lose " << player->takeDamage(2 * getAttack()) << " health. " << endl;
		}
		else{
			cout << "You lose " << player->takeDamage(getAttack()) << " health. " << endl;
		}	
	}
	else {
		cout << endl;
		return 0;
	}
	return 1;
}

void Monster::drop(Room* currentRoom) {
	for (int i = 0; i < inventory.size(); i++) {
		currentRoom->addObject(&inventory[i]);
		cout << getName() << " drops " << inventory[i].getName() << endl;
	}
	cout << endl;
}

void Monster::setGold(int golds){
	gold = golds;
}

void Monster::setInventory(vector<Item> inv) {
	 inventory = inv;
}

int Monster::getGold() {
	return gold;
}

vector<Item>* Monster::getInventory() {
	return &inventory;
}