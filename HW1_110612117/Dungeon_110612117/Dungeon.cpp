#include "Dungeon.h"


Dungeon::Dungeon() {}
void Dungeon::createPlayer() {
	string name, roleClass;
	cout << "Player Name: ";
	cin >> name;
	cout << "What role class do you want to choose?" << endl;
	cout << "0. river wizard\n1. fire warrior\n2. gardener" << endl;
	while (true) {
		cin >> roleClass;
		if (roleClass == "0") {
			roleClass = "water";
			player = Player(name, roleClass, 250, 100, 30, 10);
			break;
		}
		else if (roleClass == "1") {
			roleClass = "fire";
			player = Player(name, roleClass, 350, 50, 25, 30);
			break;
		}
		else if (roleClass == "2") {
			roleClass = "grass";
			player = Player(name, roleClass, 400, 80, 15, 50);
			break;
		}
		else {
			cout << "Wrong operation!!" << endl;
		}
	}
	system("cls");
	player.setCurrentRoom(&rooms[0]);
	player.setPreviousRoom(&rooms[0]);
}

void Dungeon::setDifficulties() {
	cout << "What difficulty do you want to choose?" << endl;
	cout << "1.Easy\n2.Normal\n3.Hard" << endl;

	while (true) {
		cin >> d;
		if (d == 1 || d == 2 || d == 3) {
			break;
		}
		else {
			cout << "Wrong operation!!" << endl;
		}
	}
}

void Dungeon::createMap() {
	setDifficulties();
	isInBattle = false;
	vector<Object*>roomObject;
	vector<Item> monItem, npcItem;
	rooms.push_back(Room(false, 0, roomObject));

	roomObject.clear();
	monItem.clear();
	npcItem.clear();
	npcItem.push_back(Item("Gardener's weeder", "Weapon", "grass", 200, 0, 100, 100, 100));
	npcItem.push_back(Item("Warrior's broken leggings", "Leggings", "fire", 50, 0, 0, 50, 20));
	npcItem.push_back(Item("Red potion", "Potion", "potion", 100, 0, 0, 0, 20));
	npcItem.push_back(Item("Wizard's wand", "Weapon", "water", 0, 0, 40, 0, 20));
	monItem.push_back(Item("Red potion", "Potion", "potion", 100, 0, 0, 0, 20));
	monItem.push_back(Item("Red potion", "Potion", "potion", 100, 0, 0, 0, 20));
	monItem.push_back(Item("Steak", "Food", "food", 20, 20, 0, 0, 10));
	roomObject.push_back(new NPC("Uncle Bob", "Hey Adventure!", npcItem));
	npcItem.clear();

	roomObject.push_back(new Monster("cute fire spirit", "fire", 20 * d, 0, 20 * d, 0 * d, 10 * d, monItem));
	monItem.clear();
	rooms.push_back(Room(false, 1, roomObject));


	roomObject.clear();
	monItem.push_back(Item("Bread", "Food", "food", 100, 0, 0, 0, 20));
	monItem.push_back(Item("Red potion", "Potion", "potion", 100, 0, 0, 0, 20));
	monItem.push_back(Item("Wizard's magic book", "Weapon", "water", 100, 100, 50, 0, 30));
	monItem.push_back(Item("Wizard's Broken armor", "Armor", "water", 50, 0, 0, 50, 25));
	roomObject.push_back(new NPC("River Godness", "Goddess", npcItem));
	npcItem.clear();

	roomObject.push_back(new Monster("Evil fairy", "water", 50 * d, 0, 50 * d, 0 * d, 20 * d, monItem));
	monItem.clear();

	roomObject.push_back(new Monster("Furious Rabbit", "grass", 100 * d, 0, 40 * d, 0 * d, 30 * d, monItem));
	monItem.clear();
	rooms.push_back(Room(false, 2, roomObject));
	
	roomObject.clear();
	npcItem.push_back(Item("Gardener's Axe", "Weapon", "grass", 20, 0, 30, 20, 20));
	npcItem.push_back(Item("Warrior's sword", "Weapon", "fire", 0, 0, 80, 10, 5));
	npcItem.push_back(Item("Gardener's broken armor", "Armor", "grass", 100, 0, 50, 100, 5));
	npcItem.push_back(Item("Warrior's double-edged sword", "Weapon", "fire", 0, 0, 150, 50, 15));
	monItem.push_back(Item("Lamb", "Food", "food", 80, 0, 0, 0, 20));
	monItem.push_back(Item("Mysterious potion", "Potion", "potion", -50, 0, -10, -10, 20));
	monItem.push_back(Item("Gardener's iron armor", "Armor", "grass", 100, 100, 50, 0, 20));
	monItem.push_back(Item("Warrior's iron armor", "Armor", "fire", 80, 0, 0, 80, 20));
	roomObject.push_back(new NPC("Rich Grandma", "Welcome to my shop", npcItem));
	npcItem.clear();

	roomObject.push_back(new Monster("Onfired mouse", "fire", 400 * d, 0, 60 * d, 20 * d, 30 * d, monItem));
	monItem.clear();

	roomObject.push_back(new Monster("water ghost", "water", 300 * d, 0, 50 * d, 25 * d, 50 * d, monItem));
	monItem.clear();

	roomObject.push_back(new Monster("GrassHopper", "grass", 50 * d, 0, 20 * d, 5 * d, 20 * d, monItem));
	monItem.clear();

	npcItem.clear();
	npcItem.push_back(Item("Gardener's iron leggings", "Leggings", "grass", 100, 0, 0, 0, 80));
	npcItem.push_back(Item("Warrior's double-edged sword", "Weapon", "fire", 0, 0, 150, 50, 65));
	roomObject.push_back(new NPC("???", "Get out of my way", npcItem));
	npcItem.clear();
	rooms.push_back(Room(false, 3, roomObject));

	roomObject.clear();
	monItem.clear();


	roomObject.push_back(new Monster("Lion", "boss", 600 * d, 0, 150 * d, 80 * d, 1000 * d, monItem));
	monItem.clear();
	rooms.push_back(Room(true, 4, roomObject));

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

void Dungeon::openInventory() {
	int num;
	while (true) {
		if (player.getInventory()->empty()) {
			cout << "Your inventory has nothing." << endl << endl;
			break;
		}
		cout << "--------Your inventory--------" << endl;
		cout << "What do you want to use?" << endl;
		cout << "0. Go back" << endl;
		for (int i = 0; i < player.getInventory()->size(); i++) {
			cout << i + 1 << ". " << (*player.getInventory())[i].getName() << endl;
		}
		cout << endl;
		cin >> num;
		system("cls");
		if (num <= player.getInventory()->size() && num > 0) {
			Item* thisItem = &(*player.getInventory())[num - 1];
			while (1) {
				if (thisItem->getTag() == "Weapon" || thisItem->getTag() == "Armor" || thisItem->getTag() == "Leggings") {
					cout << endl << "    | " << thisItem->getName() << ": Health: " << thisItem->getHealth()
						<< " Mana: " << thisItem->getMana() << " Attack: " << thisItem->getAttack()
						<< " Defense: " << thisItem->getDefense() << " |" << endl << endl;
				}
				else if (thisItem->getTag() == "Potion") {
					cout << endl << "    | " << thisItem->getName() << " : Use it use it on a monster to make " << thisItem->getHealth()
						<< " damage (ignore defense),\n " << thisItem->getMana() << " mana loss, "
						<< thisItem->getAttack() << " attack loss and " << thisItem->getDefense() << " defense loss. |" << endl << endl;
				}
				else if (thisItem->getTag() == "Food") {
					cout << endl << "    | " << thisItem->getName() << ": Eat it to restore " << thisItem->getHealth()
						<< " health, " << thisItem->getMana() << " mana, " << thisItem->getAttack() << " attack and "
						<< thisItem->getDefense() << " defense. |" << endl << endl;
				}
				cout << "Action?" << endl;
				cout << "0. Go back" << endl;
				if (thisItem->getTag() == "Weapon" || thisItem->getTag() == "Armor" || thisItem->getTag() == "Leggings") {
					cout << "1. Put It On" << endl;
				}
				else if (thisItem->getTag() == "Food") {
					cout << "1. Eat It" << endl;
				}
				else if (thisItem->getTag() == "Potion") {
					if (isInBattle) {
						cout << "1. Use on Monster during battle" << endl;
					}
				}
				cin >> op;
				system("cls");
				if (op == 0) {
					break;
				}
				else if (op == 1 && thisItem->getTag() == "Potion" && !isInBattle) {
					cout << "You aren't in battle currntly!" << endl;
				}
				else if (op == 1 && (thisItem->getTag() == "Weapon" || thisItem->getTag() == "Armor" || thisItem->getTag() == "Leggings")) {
					player.equip(thisItem);
					break;
				}
				else if (op == 1) {
					player.use(thisItem);
					break;
				}
				else {
					cout << "Wrong operation!" << endl;
				}
			}
		}
		else if (num == 0) {
			break;
		}
		else {
			cout << "Wrong Operation!" << endl;
		}
		if (isInBattle) {
			break;
		}
	}
}

void Dungeon::handleEvent(Object* o) {
	if (o->getTag() == "Monster") {
		Monster* mon = dynamic_cast<Monster*>(o);
		isInBattle = true;

		while(!player.checkIsDead() && !mon->checkIsDead()){
			player.triggerEvent(&player);
			cout << "--------Monster Status--------" << endl;
			cout << "  Name: " << mon->getName() << endl;
			cout << "  Attributes: " << mon->getRollClass() << endl;
			cout << "  Health: " << mon->getCurrentHealth() << "/" << mon->getMaxHealth() << endl;
			cout << "  Attack: " << mon->getAttack() << endl;
			cout << "  Defense: " << mon->getDefense() << endl;
			cout << endl;
			cout << "What do you want to do ?" << endl;
			cout << "1. Attack " << mon->getName() << endl;
			cout << "2. Retreat" << endl;
			cout << "3. Open Backpack" << endl;
			cin >> op;
			system("cls");
			if (op == 1) {
				if (!mon->triggerEvent(&player)) {
					cout << mon->getName() << " is dead!" << endl;
					cout << "You earn " << mon -> getGold() << " gold." << endl;
					player.setGold(player.getGold() + mon -> getGold());
					mon->drop(player.getCurrentRoom());
					player.getCurrentRoom()->popObject(mon);
					isInBattle = false;
					break;
				}
				checkGameLogic();
			}
			else if (op == 2) {
				isInBattle = false;
				player.changeRoom(player.getPreviousRoom());
				break;
			}
			else if (op == 3) {
				openInventory();
				if (mon->checkIsDead()) {
					cout << mon->getName() << " is dead!" << endl;
					cout << "You earn" << mon->getGold() << "gold." << endl;
					player.setGold(player.getGold() + mon->getGold());
					mon->drop(player.getCurrentRoom());
					player.getCurrentRoom()->popObject(mon);
					isInBattle = false;
					break;
				}
			}
			else {
				cout << "Wrong operation!" << endl;
			}
		}
	}
}

void Dungeon::handleMovement() {
	int i = 1;
	int GoArr[4] = {-1,-1,-1,-1};

	cout << "Where do you want to go?" << endl;
	if (player.getCurrentRoom()->getUpRoom() != NULL) {
		cout << i << ". go up\n";
		GoArr[0] = i;
		i++;
	}
	if (player.getCurrentRoom()->getDownRoom() != NULL) {
		cout << i << ". go down\n";
		GoArr[1] = i;
		i++;
	}
	if (player.getCurrentRoom()->getLeftRoom() != NULL) {
		cout << i << ". go left\n";
		GoArr[2] = i;
		i++;
	}
	if (player.getCurrentRoom()->getRightRoom() != NULL) {
		cout << i << ". go right\n";
		GoArr[3] = i;
		i++;
	}

	cin >> op;
	cout << op;
	system("cls");
	if (op >= 1 && op < i) {
		if (op == GoArr[0]) {
			player.changeRoom(player.getCurrentRoom()->getUpRoom());
		}
		if (op == GoArr[1]) {
			player.changeRoom(player.getCurrentRoom()->getDownRoom());
		}
		if (op == GoArr[2]) {
			player.changeRoom(player.getCurrentRoom()->getLeftRoom());
		}
		if (op == GoArr[3]) {
			player.changeRoom(player.getCurrentRoom()->getRightRoom());
		}
	}
	else {
		cout << "Wrong operation!" << endl;
	}
}

void Dungeon::chooseAction(vector<Object*> roomObject) {
	while (true) {
		checkGameLogic();
		for (int i = 0; i < roomObject.size(); i++) {		
			if (roomObject[i]->getTag() == "Monster") {
				handleEvent(roomObject[i]);
				chooseAction(player.getCurrentRoom()->getObjects());
			}
			else if (roomObject[i]->getTag() == "NPC") {
				roomObject[i]->triggerEvent(roomObject[i]);
			}
		}
		cout << ">> What do you want to do?" << endl;
		cout << "1. Move" << endl;
		cout << "2. Show Status" << endl;
		cout << "3. Save the Game" << endl;
		cout << "4. Open Inventory" << endl;
		for (int i = 0; i < roomObject.size(); i++) {
			if (roomObject[i]->getTag() == "NPC") {
				cout << i + 5 << ". Talk to the " << roomObject[i]->getName() << endl;
			}
			else {
				cout << i + 5 << ". Pick up the " << roomObject[i]->getName() << endl;
			}
		}

		cin >> op;
		system("cls");
		if (op == 1) {
			handleMovement();
		}
		else if (op == 2) {
			player.triggerEvent(&player);
		}
		else if (op == 3) {
			record.saveToFile(&player, rooms);
			cout << "Game Saved!" << endl << endl;;
		}
		else if (op == 4) {
			openInventory();
		}
		else if ((op - 5)  < roomObject.size() && (op - 5) >= 0) {
			roomObject[op - 5]->triggerEvent(&player);
		}
		else {
			cout << "Wrong operation!" << endl;
		}
		chooseAction(player.getCurrentRoom()->getObjects());
	}
}

void Dungeon::startGame() {
	while (true) {
		cout << ">> Do you want to load previous record?" << endl;
		cout << "1. Load Rrevious Record" << endl;
		cout << "2. Start a New Game" << endl;
		cin >> op;
		system("cls");
		if (op == 1 && !record.loadFromFile(&player, rooms)) {
			cout << "Start a New Game!" << endl;
			createMap();
			createPlayer();
			break;
		}
		else if (op == 2) {
			cout << "Start a New Game!" << endl;
			createMap();
			createPlayer();
			break;
		}
		else if (op != 1) {
			cout << "Wrong operation!" << endl;
		}
		else {
			break;
		}
	}
}


bool Dungeon::checkGameLogic() {
	if (player.checkIsDead()) {
		cout << ">> You Are Dead\nGameOver QAQ~~~" << endl;
		exit(1);
	}
	else if (player.getCurrentRoom()->getIsExit()) {
		for (int i = 0; i < player.getCurrentRoom()->getObjects().size(); i++) {
			if (player.getCurrentRoom()->getObjects()[i]->getTag() == "Monster") {
				return false;
			}
		}
		cout << ">> You Win!!" << endl;
		exit(1);
	}
	return false;
}

void Dungeon::runDungeon() {
	startGame();
	chooseAction(player.getCurrentRoom()->getObjects());
}