#include "Room.h"

Room::Room() {

}

Room::Room(bool isExit, int index, vector<Object*> objects)
	:isExit(isExit), index(index), objects(objects){
	upRoom = NULL;
	downRoom = NULL;
	leftRoom = NULL;
	rightRoom = NULL;
}

bool Room::popObject(Object* o) {
	for (int i = 0; i < objects.size(); i++) {
		if (objects[i] == o) {
			objects.erase(objects.begin() + i);
			return 1;
		}
	}
	return 0;
}

void Room::addObject(Object* o) {
	objects.push_back(o);
}

void Room::setUpRoom(Room* newRoom) {
	upRoom = newRoom;
}

void Room::setDownRoom(Room* newRoom) {
	downRoom = newRoom;
}

void Room::setLeftRoom(Room* newRoom) {
	leftRoom = newRoom;
}

void Room::setRightRoom(Room* newRoom) {
	rightRoom = newRoom;
}

void Room::setIsExit(bool isExit) {
	this->isExit = isExit;
}

void Room::setIndex(int index) {
	this->index = index;
}

void Room::setObjects(vector<Object*> o) {
	this->objects = o;
}

Room* Room::getUpRoom() {
	return this->upRoom;
}

Room* Room::getDownRoom() {
	return this->downRoom;
}

Room* Room::getLeftRoom() {
	return this->leftRoom;
}

Room* Room::getRightRoom() {
	return this->rightRoom;
}

vector<Object*> Room::getObjects() {
	return this->objects;
}

bool Room::getIsExit() {
	return this->isExit;
}

int Room::getIndex() {
	return this->index;
}
