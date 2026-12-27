#include "Shelf.h"
#include <iostream>

using namespace std;

static int checkId(int _id) {
	return _id > 0 ? _id : 1;
}

static double checkMaxWeight(double _maxWeight) {
	return _maxWeight > 0 ? _maxWeight : 1.0;
}

static double checkLoadedWeight(double _loadedWeight, double _maxWeight) {
	return _loadedWeight >= 0 && _loadedWeight <= _maxWeight ? _loadedWeight : 0.0;
}

static int checkLevel(int _level) {
	return _level >= 1 && _level <= 5 ? _level : 1;
}

Shelf::Shelf(int _id, double _maxWeight, double _loadedWeight, int _level)
	: id(checkId(_id)),
	maxWeight(checkMaxWeight(_maxWeight)),
	loadedWeight(checkLoadedWeight(_loadedWeight, checkMaxWeight(_maxWeight))),
  	level(checkLevel(_level)) {

	showInfo("Constructor with parameters (all)");
}

Shelf::Shelf(int _id)
	: Shelf(_id, 1.0, 0.0, 1) {

	showInfo("Constructor with parameters (except: maxWeight, loadedWeight, level)");
}

Shelf::Shelf()
	: Shelf(1, 1.0, 0.0, 1) {

	showInfo("Default constructor");
}

Shelf::~Shelf() {
	cout << "Shelf destructor | id: " << id << endl;
}

void Shelf::showInfo(const char* info) const {
	cout << "Shelf: " << info << " | ";
	print();
}

int Shelf::getId() const {
	return id;
}

double Shelf::getMaxWeight() const {
	return maxWeight;
}

double Shelf::getLoadedWeight() const {
	return loadedWeight;
}

int Shelf::getLevel() const {
	return level;
}

void Shelf::print() const {
	cout << "id: " << getId()
		<< " | maxWeight: " << getMaxWeight()
		<< " | loadedWeight: " << getLoadedWeight()
		<< " | level: " << getLevel() << endl;
}

bool Shelf::hasSameId(const Shelf& other) const {
	return id == other.id;
}

void Shelf::setMaxWeight(double _maxWeight) {
	if (_maxWeight > 0 && _maxWeight >= loadedWeight) {
		maxWeight = _maxWeight;
	}
}

// 14
Shelf& Shelf::operator+=(int n) {
	double newMaxWeight = maxWeight + n;

	if (newMaxWeight > 0 && newMaxWeight >= loadedWeight) {
		maxWeight = newMaxWeight;
	}

	return *this;
}

Shelf operator+(const Shelf& obj, int n) {
	Shelf temp{obj};
	temp += n;
	return temp;
}

Shelf operator+(int n, const Shelf& obj) {
	return obj + n;
}

std::ostream& operator<<(std::ostream& os, const Shelf& obj) {
	os << "id: " << obj.id
		<< " | maxWeight: " << obj.maxWeight
		<< " | loadedWeight: " << obj.loadedWeight
		<< " | level: " << obj.level;

	return os;
}

std::istream& operator>>(std::istream& is, Shelf& obj) {
	int id;
	double maxWeight;
	double loadedWeight;
	int level;

	is >> id >> maxWeight >> loadedWeight >> level;

	if (is.fail()) {
		return is;
	}

	obj.id = checkId(id);
	obj.maxWeight = checkMaxWeight(maxWeight);
	obj.loadedWeight = checkLoadedWeight(loadedWeight, obj.maxWeight);
	obj.level = checkLevel(level);

	return is;
}