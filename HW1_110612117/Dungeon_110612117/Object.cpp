#include "Object.h"


Object::Object() {

}

Object::Object(string name, string tag, string rollClass)
	: name(name), tag(tag), rollClass(rollClass){

}

void Object::setName(string name) {
	this->name = name;
}

void Object::setTag(string tag) {
	this->tag = tag;
}

void Object::setRollClass(string rollClass) {
	this->rollClass = rollClass;
}

string Object::getName() {
	return this->name;
}

string Object::getTag() {
	return this->tag;
}

string Object::getRollClass() {
	return this->rollClass;
}