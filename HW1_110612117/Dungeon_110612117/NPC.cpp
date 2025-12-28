#include <ctime>
#include <cstdlib>
#include "NPC.h"

NPC::NPC() {

}

NPC::NPC(string name, string script, vector<Item> commodity)
	:GameCharacter(name, "NPC", "", 0, 0, 0, 0) {
	setScript(script);
	setInventory(commodity);
}

void NPC::listCommodity() {
	for (int i = 0; i < getInventory()->size(); i++) {
		cout << inventory[i].getName() << endl;
	}
}

bool NPC::triggerEvent(Object* o) {
	if (o->getTag() == "Player") {
		Player* player = dynamic_cast<Player*>(o);
		int op;		
		if (getTag() == "NPC") {
			if (getScript() == "Goddess") {
				srand(time(NULL));
				int tmp = rand() % 5 + 2;
				setMaxHealth(tmp);
				setCurrentHealth(tmp);
				cout << "You encounter goddess of the lake!" << endl;
				cout << "You need to at least make a wish to pass it" << endl;
				cout << "It costs 20 gold per wish" << endl;
				if (player->getGold() < 20) {
					cout << "You were thrown into the river due to lack of money." << endl;
					player->setCurrentHealth(-1);
					return true;
				}
				while (true) {
					if (getCurrentHealth() == 0) {
						cout << "!!!!!The wish comes true!!!!!!" << endl;
						cout << "You get 20 health and defense" << endl;
						player->updateStates(20, 0, 0, 20);
						break;
					}
					else {
						cout << "Do you want to make a wish ?" << endl;
						cout << "1. Make a wish." << endl;
						cout << "0. Leave." << endl;
						cout << "Money left : " << player->getGold() << endl << endl;
						cin >> op;
					}

					if (op == 0 && getMaxHealth() == getCurrentHealth()) {
						cout << "You need to at least make a wish to pass it" << endl;
					}
					else if (op == 0) {
						break;
					}
					else if (op == 1) {
						if (player->getGold() <= 20) {
							cout << "You have not enough money !!" << endl;
							break;
						}
						setCurrentHealth(getCurrentHealth() - 1);
						if (getCurrentHealth() != 0) {
							cout << "Nothing happened." << endl << endl;
						}
						player->setGold(player->getGold() - 20);
					}
					else {
						cout << "Wrong operation!!" << endl;
					}
				}
			}
			else if (!inventory.empty()) {
				 while (true) {
					cout << getName() << " " << getScript() << endl;
					for (int i = 0; i < inventory.size(); i++) {
						cout << i + 1 << "." << inventory[i].getName()
							<< " : " << inventory[i].getGold() << " dallors." << endl;
					}
					cout << "0. Leave." << endl;
					cout << "Gold Left: " << player->getGold() << endl;
					cin >> op;
					if (op > 0 && op <= inventory.size()) {
						if (player->getGold() >= inventory[op - 1].getGold()) {
							cout << "You've bought " << inventory[op - 1].getName() << " !" << endl;
							player->addItem(inventory[op - 1]);
							player->setGold(player->getGold() - inventory[op - 1].getGold());
							inventory.erase(inventory.begin() + op - 1);
						}
						else {
							cout << "Not enough gold!" << endl;
						}
					}
					else if (op == 0) {
						cout << "You're welcome!" << endl;
						break;
					}
					else{
						cout << "Wrong operation!" << endl;
					}
				 }
			}
			else{
				cout << "You're welcome!" << endl << endl;
			}
		}
	}
	else {
		cout << getName() << " : " << getScript() << endl << endl;
	}
	return true;
}

void NPC::setScript(string newScript) {
	script = newScript;
}

void NPC::setInventory(vector<Item> inv) {
	inventory = inv;
}

string NPC::getScript() {
	return script;
}

vector<Item>* NPC::getInventory() {
	return &inventory;
}

