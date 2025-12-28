#ifndef ENEMY_H_INCLUDED
#define ENEMY_H_INCLUDED

#include <iostream>
#include <string>
#include <vector>
#include "GameCharacter.h"
#include "Player.h"

using namespace std;

class Monster: public GameCharacter
{
private:
    vector<Item> inventory;
    int gold;
public:
    Monster();
    Monster(string,string,int,int,int,int,int, vector<Item>);

    /* Virtual function that you need to complete   */
    /* In Monster, this function should deal with   */
    /* the combat system.                           */
    void drop(Room* currentRoom);
    bool triggerEvent(Object*);
    void setGold(int);
    void setInventory(vector<Item>);
    int getGold();
    vector<Item>* getInventory();
    
};


#endif // ENEMY_H_INCLUDED
