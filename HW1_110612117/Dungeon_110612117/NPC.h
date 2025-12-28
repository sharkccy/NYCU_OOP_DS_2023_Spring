#ifndef NPC_H_INCLUDED
#define NPC_H_INCLUDED

#include <iostream>
#include <string>
#include <vector>
#include "GameCharacter.h"
#include "Player.h"
#include "Item.h"

using namespace std;

class NPC: public GameCharacter
{
private:
    string script;
    vector<Item> inventory;
public:
    NPC();
    NPC(string, string, vector<Item>);
    void listCommodity(); /*print all the Item in this NPC*/
    void setInventory(vector<Item>);
    /* Virtual function that you need to complete   */
    /* In NPC, this function should deal with the   */
    /* transaction in easy implementation           */
    bool triggerEvent(Object*);

    /* Set & Get function*/
    void setScript(string);
    string getScript();
    vector<Item>* getInventory();
};


#endif // NPC_H_INCLUDED
