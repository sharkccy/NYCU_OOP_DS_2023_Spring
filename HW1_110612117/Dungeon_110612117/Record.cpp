#include "Record.h"

Record::Record() {

}

void Record::saveToFile(Player* player, vector<Room>& rooms) {
	ofstream output_player("playerRec.txt");
	ofstream output_room("roomRec.txt");

	savePlayer(player, output_player);
	saveRooms(rooms, output_room);

	output_player.close();
	output_room.close();
}

bool Record::loadFromFile(Player* player, vector<Room>& rooms) {

	ifstream input_player("playerRec.txt");
	if (!input_player) {
		cout << "No previous record..." << endl;
		return 0;
	}
	ifstream input_room("roomRec.txt");
	if (!input_room) {
		cout << "No previous record..." << endl;
		return 0;
	}

	loadRooms(rooms, input_room);
	loadPlayer(player, rooms, input_player);

	input_player.close();
	input_room.close();
	return 1;
}

void Record::savePlayer(Player* player, ofstream& playerRec) {
	playerRec << player->getName() << endl;
	playerRec << player->getTag() << endl;
	playerRec << player->getRollClass() << endl;
	playerRec << player->getMaxHealth() << endl;
	playerRec << player->getCurrentHealth() << endl;
	playerRec << player->getMaxMana() << endl;
	playerRec << player->getCurrentMana() << endl;
	playerRec << player->getAttack() << endl;
	playerRec << player->getDefense() << endl;
	playerRec << player->getGold() << endl;
	playerRec << player->getCurrentRoom()->getIndex() << endl;
	playerRec << player->getPreviousRoom()->getIndex() << endl;

	if (player->getWeapon() != NULL) {
		playerRec << 1 << endl;
		playerRec << player->getWeapon()->getName() << endl;
		playerRec << player->getWeapon()->getTag() << endl;
		playerRec << player->getWeapon()->getRollClass() << endl;
		playerRec << player->getWeapon()->getHealth() << endl;
		playerRec << player->getWeapon()->getMana() << endl;
		playerRec << player->getWeapon()->getAttack() << endl;
		playerRec << player->getWeapon()->getDefense() << endl;
		playerRec << player->getWeapon()->getGold() << endl;
	}
	else {
		playerRec << 0 << endl;
	}
	if (player->getArmor() != NULL) {
		playerRec << 1 << endl;
		playerRec << player->getArmor()->getName() << endl;
		playerRec << player->getArmor()->getTag() << endl;
		playerRec << player->getArmor()->getRollClass() << endl;
		playerRec << player->getArmor()->getHealth() << endl;
		playerRec << player->getArmor()->getMana() << endl;
		playerRec << player->getArmor()->getAttack() << endl;
		playerRec << player->getArmor()->getDefense() << endl;
		playerRec << player->getArmor()->getGold() << endl;
	}
	else {
		playerRec << 0 << endl;
	}

	if (player->getLeggings() != NULL) {
		playerRec << 1 << endl;
		playerRec << player->getLeggings()->getName() << endl;
		playerRec << player->getLeggings()->getTag() << endl;
		playerRec << player->getLeggings()->getRollClass() << endl;
		playerRec << player->getLeggings()->getHealth() << endl;
		playerRec << player->getLeggings()->getMana() << endl;
		playerRec << player->getLeggings()->getAttack() << endl;
		playerRec << player->getLeggings()->getDefense() << endl;
		playerRec << player->getLeggings()->getGold() << endl;
	}
	else {
		playerRec << 0 << endl;
	}
	vector<Item> inv = *(player->getInventory());
	playerRec << player->getInventory()->size() << endl;
	for (int i = 0; i < inv.size(); i++) {
		playerRec << inv[i].getName() << endl;
		playerRec << inv[i].getTag() << endl;
		playerRec << inv[i].getRollClass() << endl;
		playerRec << inv[i].getHealth () << endl;
		playerRec << inv[i].getMana() << endl;
		playerRec << inv[i].getAttack() << endl;
		playerRec << inv[i].getDefense() << endl;
		playerRec << inv[i].getGold() << endl;
	}
}

void Record::saveRooms(vector<Room>& rooms, ofstream& roomsRec) {
	roomsRec << rooms.size() << endl;
	for (int i = 0; i < rooms.size(); i++) {
		roomsRec << rooms[i].getIndex() << endl;
		roomsRec << rooms[i].getIsExit() << endl;
		roomsRec << rooms[i].getObjects().size() << endl;
		for (int j = 0; j < rooms[i].getObjects().size(); j++) {
			if (rooms[i].getObjects()[j]->getTag() == "Monster") {
				Monster* mon = dynamic_cast<Monster*>(rooms[i].getObjects()[j]);
				roomsRec << mon->getTag() << endl;
				roomsRec << mon->getName() << endl;
				roomsRec << mon->getRollClass() << endl;
				roomsRec << mon->getMaxHealth() << endl;
				roomsRec << mon->getCurrentHealth() << endl;
				roomsRec << mon->getMaxMana() << endl;
				roomsRec << mon->getCurrentMana() << endl;
				roomsRec << mon->getAttack() << endl;
				roomsRec << mon->getDefense() << endl;
				roomsRec << mon->getGold() << endl;
				vector<Item> inv = *(mon->getInventory());
				roomsRec << inv.size() << endl;
				for (int k = 0; k < inv.size(); k++) {
					roomsRec << inv[k].getName() << endl;
					roomsRec << inv[k].getTag() << endl;
					roomsRec << inv[k].getRollClass() << endl;
					roomsRec << inv[k].getHealth() << endl;
					roomsRec << inv[k].getMana() << endl;
					roomsRec << inv[k].getAttack() << endl;
					roomsRec << inv[k].getDefense() << endl;
					roomsRec << inv[k].getGold() << endl;
				}
			}
			else if (rooms[i].getObjects()[j]->getTag() == "NPC") {
				NPC* npc = dynamic_cast<NPC*>(rooms[i].getObjects()[j]);
				roomsRec << npc->getTag() << endl;
				roomsRec << npc->getName() << endl;
				roomsRec << npc->getScript() << endl;
				vector<Item> inv = *(npc->getInventory());
				roomsRec << inv.size() << endl;
				for (int k = 0; k < inv.size(); k++) {
					roomsRec << inv[k].getName() << endl;
					roomsRec << inv[k].getTag() << endl;
					roomsRec << inv[k].getRollClass() << endl;
					roomsRec << inv[k].getHealth() << endl;
					roomsRec << inv[k].getMana() << endl;
					roomsRec << inv[k].getAttack() << endl;
					roomsRec << inv[k].getDefense() << endl;
					roomsRec << inv[k].getGold() << endl;
				}
			}
			else {
				Item* item = dynamic_cast<Item*>(rooms[i].getObjects()[j]);
				roomsRec << item->getName() << endl;
				roomsRec << item->getTag() << endl;
				roomsRec << item->getRollClass() << endl;
				roomsRec << item->getHealth() << endl;
				roomsRec << item->getMana() << endl;
				roomsRec << item->getAttack() << endl;
				roomsRec << item->getDefense() << endl;
				roomsRec << item->getGold() << endl;
			}
			
		}
	}
}

void Record::loadPlayer(Player* player, vector<Room>& rooms, ifstream& playerRec) {
	string name, tag, rollClass;
	int maxHealth, currentHealth, maxMana, currentMana, attack, defense, gold, 
		roomIndex, inventoryCount, identifier, health, mana;
	vector<Item> inventory;
	getline(playerRec, name);
	playerRec >> tag >> rollClass >> maxHealth >> currentHealth >> maxMana >> currentMana
		>> attack >> defense >> gold;
	player->setName(name);
	player->setTag(tag);
	player->setRollClass(rollClass);
	player->setMaxHealth(maxHealth);
	player->setCurrentHealth(currentHealth);
	player->setMaxMana(maxMana);
	player->setCurrentMana(currentMana);
	player->setAttack(attack);
	player->setDefense(defense);
	player->setGold(gold);

	playerRec >> roomIndex;
	player->setCurrentRoom(&rooms[roomIndex]);
	playerRec >> roomIndex;
	player->setPreviousRoom(&rooms[roomIndex]);

	playerRec >> identifier;
	if (identifier) {
		playerRec.ignore();
		getline(playerRec, name);
		playerRec >> tag >> rollClass >> health >> mana >> attack >> defense >> gold;
		player->setWeapon(new Item(name, tag, rollClass, health, mana, attack, defense, gold));
	}

	playerRec >> identifier;
	if (identifier) {
		playerRec.ignore();
		getline(playerRec, name);
		playerRec >> tag >> rollClass >> health >> mana >> attack >> defense >> gold;
		player->setArmor(new Item(name, tag, rollClass, health, mana, attack, defense, gold));
	}

	playerRec >> identifier;
	if (identifier) {
		playerRec.ignore();
		getline(playerRec, name);
		playerRec >> tag >> rollClass >> health >> mana >> attack >> defense >> gold;
		player->setLeggings(new Item(name, tag, rollClass, health, mana, attack, defense, gold));
	}

	playerRec >> inventoryCount;
	for (int i = 0; i < inventoryCount; i++) {
		playerRec.ignore();
		getline(playerRec, name);
		playerRec >> tag >> rollClass >> health >> mana >> attack >> defense >> gold;
		inventory.push_back(Item(name, tag, rollClass, health, mana, attack, defense, gold));
	}
	player->setInventory(inventory);
}

void Record::loadRooms(vector<Room>& rooms, ifstream& roomRec) {
	int totalRoomNum, index, totalObjectNum, inventoryNum, maxHealth, currentHealth, health, maxMana,
		currentMana, mana, attack, defense, gold;
	bool isExit;
	string name, tag, rollClass, script;
	vector<Object*> roomObject;
	vector<Item> inventory;
	NPC* npc;
	Item* item;
	Object* object;
	Monster* mon;
	Room* room;
	
	roomRec >> totalRoomNum;

	while (totalRoomNum--) {
		roomObject.clear();
		roomRec >> index >> isExit >> totalObjectNum;
		room = new Room(isExit, index, roomObject);
		for (int i = 0; i < totalObjectNum; i++) {
			roomRec >> tag;
			if (tag == "Monster") {
				inventory.clear();
				roomRec.ignore();
				getline(roomRec, name);
				roomRec >> rollClass >> maxHealth >> currentHealth >> maxMana
						>> currentMana >> attack >> defense >> gold >> inventoryNum;
				mon = new Monster(name,rollClass, currentHealth, currentMana, attack, defense, gold, inventory);
				mon->setCurrentHealth(currentHealth);
				for (int j = 0; j < inventoryNum; j++) {
					roomRec.ignore();
					getline(roomRec,name);
					roomRec >> tag >> rollClass >> health >> mana >> attack >> defense >> gold;
					inventory.push_back(Item(name, tag, rollClass, health, mana, attack, defense, gold));
				}
				mon->setInventory(inventory);
				roomObject.push_back(mon);
			}
			else if (tag == "NPC") {
				inventory.clear();
				roomRec.ignore();
				getline(roomRec, name);
				getline(roomRec, script);
				roomRec >> inventoryNum;
				npc = new NPC(name, script, inventory);
				npc->setScript(script);
				for (int j = 0; j < inventoryNum; j++) {
					roomRec.ignore();
					getline(roomRec, name);
					roomRec >> tag >> rollClass >> health >> mana >> attack >> defense >> gold;
					inventory.push_back(Item(name, tag, rollClass, health, mana, attack, defense, gold));
				}
				npc->setInventory(inventory);
				roomObject.push_back(npc);
			}
			else {
				roomRec.ignore();
				getline(roomRec, name);
				roomRec >> rollClass >> health >> mana >> attack >> defense >> gold;
				roomObject.push_back(new Item(name, tag, rollClass,health, mana, attack, defense, gold));
			}
		}
		room->setObjects(roomObject);
		rooms.push_back(*room);
	}
	rooms[0].setUpRoom(&rooms[1]);
	rooms[0].setDownRoom(&rooms[2]);
	rooms[0].setLeftRoom(&rooms[3]);
	rooms[0].setRightRoom(&rooms[4]);

	rooms[1].setUpRoom(NULL);
	rooms[1].setDownRoom(&rooms[0]);
	rooms[1].setLeftRoom(NULL);
	rooms[1].setRightRoom(NULL);

	rooms[2].setUpRoom(&rooms[0]);
	rooms[2].setDownRoom(NULL);
	rooms[2].setLeftRoom(NULL);
	rooms[2].setRightRoom(NULL);

	rooms[3].setUpRoom(NULL);
	rooms[3].setDownRoom(NULL);
	rooms[3].setLeftRoom(NULL);
	rooms[3].setRightRoom(&rooms[0]);

	rooms[4].setUpRoom(NULL);
	rooms[4].setDownRoom(NULL);
	rooms[4].setLeftRoom(&rooms[0]);
	rooms[4].setRightRoom(NULL);
}