#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED

#include <iostream>
#include <string>
#include <vector>
#include "GameCharacter.h"
#include "Room.h"
#include "Item.h"
using namespace std;

class Item;

class Player: public GameCharacter
{
private:
    Room* currentRoom;
    Room* previousRoom;
    Item* weapon = NULL;
    Item* armor = NULL;
    Item* leggings = NULL;
    vector<Item> inventory;
    int gold = 100;
public:
    Player();
    Player(string,string,int,int,int,int);
    void addItem(Item);
    void popItem(Item*);
    void equip(Item*);
    void use(Item*);
    void changeRoom(Room*);

    /* Virtual function that you need to complete   */
    /* In Player, this function should show the     */
    /* status of player.                            */
    bool triggerEvent(Object*);

    /* Set & Get function*/
    void setGold(int);
    void setWeapon(Item*);
    void setArmor(Item*);
    void setLeggings(Item*);
    void setCurrentRoom(Room*);
    void setPreviousRoom(Room*);
    void setInventory(vector<Item>);
    int getGold();
    Item* getWeapon();
    Item* getArmor();
    Item* getLeggings();
    Room* getCurrentRoom();
    Room* getPreviousRoom();
    vector<Item>* getInventory();
};

#endif // PLAYER_H_INCLUDED
