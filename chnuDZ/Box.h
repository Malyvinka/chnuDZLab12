#ifndef BOX_H
#define BOX_H
#include <iostream>

class Box {
private:
	int id;
	double weight;
	double volume;
	bool fragile;

	void showInfo(const char* info) const;

public:
	Box(int _id = 1, double _weight = 1.0, double _volume = 1.0, bool _fragile = false);

	//Деструктор з лабораторної роботи №12 залишається, тому moveоперації компілятор не створює, і std::move для цього класу працює як копіювання.
	~Box();

	int getId() const;
	double getWeight() const;
	double getVolume() const;
	bool isFragile() const;

	void print() const;

	bool hasSameId(const Box& other) const;

	void setWeight(double _weight);

	bool operator==(const Box& rhs) const;
	bool operator!=(const Box& rhs) const;
	bool operator<(const Box& rhs) const;

	Box& operator++();
	Box operator++(int);

	friend std::ostream& operator<<(std::ostream& os, const Box& obj);
};

#endif