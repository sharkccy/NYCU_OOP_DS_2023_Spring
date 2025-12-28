#include "Player.h"
#include "Monster.h"

Player::Player(){
	
}

Player::Player(string name, string rollClass, int health, int mana, int attack, int defense)
	:GameCharacter(name,"Player",rollClass, health, mana, attack, defense) {
}

void Player::addItem(Item i) {
	inventory.push_back(i);
}

void Player::popItem(Item* item) {
	for (int i = 0; i < inventory.size(); ++i) {
		if ((inventory[i].getName() == item->getName())) {
			inventory.erase(inventory.begin() + i);
			break;
		}
	}
}

void Player::changeRoom(Room* nextRoom) {
	previousRoom = currentRoom;
	currentRoom = nextRoom;
}

bool Player::triggerEvent(Object* o) {
	Player* player = dynamic_cast<Player*>(o);
	cout << "--------CurrentStatus--------"<< endl;
	cout << "  Player name: " << player->getName() << endl;
	cout << "  Attribute: " << player->getRollClass() << endl;
	cout << "  Health: " << player->getCurrentHealth() << "/" << player->getMaxHealth() << endl;
	cout << "  Mana: " << player->getCurrentMana() << "/" << player->getMaxMana() << endl;
	cout << "  Attack: " << player->getAttack() << endl;
	cout << "  Defense: " << player->getDefense() << endl;
	cout << "  Gold: " << player->getGold() << endl;
	cout << "  Equipment " << endl;
	if (getWeapon() == NULL) {
		cout << "  Weapon: empty" << endl;
	}
	else {
		cout << "  Weapon: " << player->getWeapon()->getName() << endl;
	}

	if (getArmor() == NULL) {
		cout << "  Armor: empty" << endl;
	}
	else {
		cout << "  Armor: " << player->getArmor()->getName() << endl;
	}

	if (getLeggings() == NULL) {
		cout << "  Leggings: empty" << endl;
	}
	else {
		cout << "  Leggings: " << player->getLeggings()->getName() << endl;
	}

	cout << endl;
	return true;
}

void Player::setInventory(vector<Item> inv) {
	this->inventory = inv;
}

void Player::setGold(int golds) {
	this->gold = golds;
}

void Player::setCurrentRoom(Room* room) {
	currentRoom = room;
}

void Player::setPreviousRoom(Room* room) {
	previousRoom = room;
}



void Player::setWeapon(Item* item) {
	weapon = item;
}

void Player::setArmor(Item* item) {
	armor = item;
}

void Player::setLeggings(Item* item) {
	leggings = item;
}

void Player::equip(Item* item) {
	if (item->getRollClass() == getRollClass()) {
		item = new Item(item->getName(), item->getTag(), item->getRollClass(),
			item->getHealth() * 2, item->getMana() * 2, item->getAttack() * 2, item->getDefense() * 2, item->getGold());
	}
	if (item->getTag() == "Weapon") {
		if(getWeapon() == NULL) {
			setWeapon(new Item(item -> getName(), item->getTag(), item->getRollClass(),item->getHealth(), item->getMana(), item->getAttack(), item->getDefense(), item->getGold()));
			updateStates(item->getHealth(), item->getMana(),
			item->getAttack(), item->getDefense());
			popItem(item);
		}
		else {
			Item* nowEquipped = getWeapon();
			updateStates(-getWeapon()->getHealth(),-getWeapon()->getMana(),
				-getWeapon()->getAttack(), -getWeapon()->getDefense());
			if (nowEquipped->getRollClass() == getRollClass()) {
				setWeapon(new Item(nowEquipped->getName(), nowEquipped->getTag(), nowEquipped->getRollClass(),
					nowEquipped->getHealth() / 2, nowEquipped->getMana() / 2, nowEquipped->getAttack() / 2, nowEquipped->getDefense() / 2, item->getGold()));
			}
			addItem(*getWeapon());
			setWeapon((new Item(item->getName(), item->getTag(), item->getRollClass(), item->getHealth(), item->getMana(), item->getAttack(), item->getDefense(), item->getGold())));
			updateStates(item->getHealth(), item->getMana(), item->getAttack(), item->getDefense());
			popItem(item);
		}
	}
	else if (item->getTag() == "Armor") {
		if (getArmor() == NULL) {
			setArmor((new Item(item->getName(), item->getTag(), item->getRollClass(), item->getHealth(), item->getMana(), item->getAttack(), item->getDefense(), item->getGold())));
			updateStates(item->getHealth(), item->getMana(),
				item->getAttack(), item->getDefense());
			popItem(item);
			
		}
		else {
			Item* nowEquipped = getArmor();
			updateStates(getArmor()->getHealth(),getArmor()->getMana(),
				-getArmor()->getAttack(), -getArmor()->getDefense());
			if (nowEquipped->getRollClass() == getRollClass()) {
				setArmor(new Item(nowEquipped->getName(), nowEquipped->getTag(), nowEquipped->getRollClass(),
					nowEquipped->getHealth() / 2, nowEquipped->getMana() / 2, nowEquipped->getAttack() / 2, nowEquipped->getDefense() / 2, item->getGold()));
			}
			addItem(*getArmor());
			setArmor((new Item(item->getName(), item->getTag(), item->getRollClass(), item->getHealth(), item->getMana(), item->getAttack(), item->getDefense(), item->getGold())));
			updateStates(item->getHealth(), item->getMana(), item->getAttack(), item->getDefense());
			popItem(item);
			
		}
	}
	else if (item->getTag() == "Leggings") {
		if (getLeggings() == NULL) {
			setLeggings(new Item(item->getName(), item->getTag(), item->getRollClass(), item->getHealth(), item->getMana(), item->getAttack(), item->getDefense(), item->getGold()));
			updateStates(item->getHealth(), item->getMana(),
				item->getAttack(), item->getDefense());
			popItem(item);
		}
		else {
			Item* nowEquipped = getLeggings();
			nowEquipped = getLeggings();
			updateStates(-getLeggings()->getHealth(), -getLeggings()->getMana(),
				-getLeggings()->getAttack(), -getLeggings()->getDefense());
			if (nowEquipped->getRollClass() == getRollClass()) {
				setLeggings(new Item(nowEquipped->getName(), nowEquipped->getTag(), nowEquipped->getRollClass(),
					nowEquipped->getHealth() / 2, nowEquipped->getMana() / 2, nowEquipped->getAttack() / 2, nowEquipped->getDefense() / 2, item->getGold()));
			}
			addItem(*getLeggings());
			setLeggings((new Item(item->getName(), item->getTag(), item->getRollClass(), item->getHealth(), item->getMana(), item->getAttack(), item->getDefense(), item->getGold())));
			updateStates(item->getHealth(), item->getMana(), item->getAttack(), item->getDefense());
			popItem(item);
		}
	}
}

void Player::use(Item* item) {
	if (item->getTag() == "Food") {
		cout << "You've got " << item->getHealth() << " health, " << item->getMana() << " mana, "
			<< item->getAttack() << " attack and " << item->getDefense() << " defense ." << endl;
		updateStates(item->getHealth(), item->getMana(), item->getAttack(), item->getDefense());
		popItem(item);
	}
	else if (item->getTag() == "Potion") {
		vector<Object*> roomObject = getCurrentRoom()->getObjects();
		for (int i = 0; i < roomObject.size(); i++) {
			if (roomObject[i]->getTag() == "Monster") {
				Monster* mon = dynamic_cast<Monster*>(roomObject[i]);
				cout << "The potion makes " << mon->getName() << " lose " << item->getHealth() << " health, " << item->getMana() << "mana, "
					<< item->getAttack() << " attack and " << item->getDefense() << " defense." << endl;
				mon->updateStates(-item->getHealth(), -item->getMana(), -item->getAttack(), -item->getDefense());
				popItem(item);
				break;
			}
		}
	}
}

int Player::getGold() {
	return gold;
}

Item* Player::getWeapon() {
	return weapon;
}

Item* Player::getArmor() {
	return armor;
}

Item* Player::getLeggings() {
	return leggings;
}

Room* Player::getCurrentRoom() {
	return currentRoom;
}

Room* Player::getPreviousRoom() {
	return previousRoom;
}

vector<Item>* Player::getInventory() {
	return &inventory;
}
