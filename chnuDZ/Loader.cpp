#include "Loader.h"
#include <iostream>

using namespace std;

// 13 ->
int Loader::copyCount = 0;
int Loader::moveCount = 0;
// 13 <-

Loader::Loader()
	: id(1), strength(1), boxesCarried(0), tired(false), note(new int(0)) {

	showInfo("Default constructor");
}

Loader::Loader(int _id)
	: id(_id > 0 ? _id : 1), strength(1), boxesCarried(0), tired(false), note(new int(0)) {

	showInfo("Constructor with parameters (except: strength, boxesCarried, tired)");
}

Loader::Loader(int _id, int _strength, int _boxesCarried, bool _tired)
	: id(_id > 0 ? _id : 1),
	strength(_strength > 0 && _strength <= 10 ? _strength : 1),
	boxesCarried(_boxesCarried >= 0 && _boxesCarried <= 20 ? _boxesCarried : 0),
	tired(_tired),
	note(new int(0)) {

	showInfo("Constructor with parameters (all)");
}

Loader::Loader(const Loader& other)
	: id(other.id),
	strength(other.strength),
	boxesCarried(other.boxesCarried),
	tired(other.tired),
	//note(new int(*other.note))
	note(other.note != nullptr ? new int(*other.note) : nullptr) {

	copyCount++; // 13 <-
	showInfo("Copy constructor");
}

// 14 ->
Loader& Loader::operator=(const Loader& rhs) {
	if (this == &rhs) {
		return *this;
	}

	delete note;

	id = rhs.id;
	strength = rhs.strength;
	boxesCarried = rhs.boxesCarried;
	tired = rhs.tired;
	note = rhs.note != nullptr ? new int(*rhs.note) : nullptr;

	copyCount++;
	showInfo("Copy assignment");

	return *this;
}

Loader& Loader::operator=(Loader&& rhs) noexcept {
	if (this == &rhs) {
		return *this;
	}

	delete note;

	id = rhs.id;
	strength = rhs.strength;
	boxesCarried = rhs.boxesCarried;
	tired = rhs.tired;
	note = rhs.note;

	rhs.note = nullptr;

	moveCount++;
	showInfo("Move assignment");

	return *this;
}
// 14 <-

// 13 ->
Loader::Loader(Loader&& other) noexcept
	: id(other.id),
	strength(other.strength),
	boxesCarried(other.boxesCarried),
	tired(other.tired),
	note(other.note) {

	other.note = nullptr;

	moveCount++;
	showInfo("Move constructor");
}
// 13 <-

// 13 -> ну бо в с++ зроблено так, що delete для nullptr нічого не робе, просто ігноре /if (ptr == nullptr) return;/ <-
Loader::~Loader() {
	cout << "Loader destructor | id: " << id << endl;
	delete note;
}

void Loader::showInfo(const char* info) const {
	cout << "Loader: " << info << " | ";
	print();
}

int Loader::getId() const {
	return id;
}

int Loader::getStrength() const {
	return strength;
}

int Loader::getBoxesCarried() const {
	return boxesCarried;
}

bool Loader::isTired() const {
	return tired;
}

int Loader::getNote() const {
	return note != nullptr ? *note : 0;
}

// 13 -> (if (isMovedFrom())...)
void Loader::print() const {
	cout << "id: " << getId()
		<< " | strength: " << getStrength()
		<< " | boxesCarried: " << getBoxesCarried()
		<< " | tired: " << (isTired() ? "true" : "false")
		<< " | note: ";

	if (isMovedFrom()) {
		cout << "moved";
	}
	else {
		cout << getNote();
	}

	cout << endl;
}
// 13 <-

// 13 ->
int Loader::getCopyCount() {
	return copyCount;
}

int Loader::getMoveCount() {
	return moveCount;
}

void Loader::resetCounters() {
	copyCount = 0;
	moveCount = 0;
}

bool Loader::isMovedFrom() const {
	return note == nullptr;
}
// 13 <-

bool Loader::hasSameId(const Loader& other) const {
	return id == other.id;
}

void Loader::setStrength(int _strength) {
	if (_strength > 0 && _strength <= 10) {
		strength = _strength;
	}
}

// 13 -> (if (note == nullptr)...)
void Loader::setNote(int _note) {
	if (note == nullptr) {
		note = new int(_note);
	}
	else {
		*note = _note;
	}
}
// 13 <-

// 14 ->
std::ostream& operator<<(std::ostream& os, const Loader& obj) {
	os << "id: " << obj.id
		<< " | strength: " << obj.strength
		<< " | boxesCarried: " << obj.boxesCarried
		<< " | tired: " << (obj.tired ? "true" : "false")
		<< " | note: ";

	if (obj.note == nullptr) {
		os << "moved";
	}
	else {
		os << *obj.note;
	}

	return os;
}

bool operator==(const Loader& lhs, const Loader& rhs) {
	if (lhs.id != rhs.id ||
		lhs.strength != rhs.strength ||
		lhs.boxesCarried != rhs.boxesCarried ||
		lhs.tired != rhs.tired) {
		return false;
	}

	if (lhs.note == nullptr || rhs.note == nullptr) {
		return lhs.note == rhs.note;
	}

	return *lhs.note == *rhs.note;
}

bool operator!=(const Loader& lhs, const Loader& rhs) {
	return !(lhs == rhs);
}

bool Loader::operator!() const {
	return note == nullptr;
}

bool operator<(const Loader& lhs, const Loader& rhs) {
	return lhs.getId() < rhs.getId();
}