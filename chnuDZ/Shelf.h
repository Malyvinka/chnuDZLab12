#pragma once
#include <iostream>

class Shelf {
private:
	int id;
	double maxWeight;
	double loadedWeight;
	int level;

	void showInfo(const char* info) const;

public:
	Shelf();
	Shelf(int _id);
	Shelf(int _id, double _maxWeight, double _loadedWeight, int _level);

	~Shelf();

	int getId() const;
	double getMaxWeight() const;
	double getLoadedWeight() const;
	int getLevel() const;

	void print() const;

	bool hasSameId(const Shelf& other) const;

	void setMaxWeight(double _maxWeight);

	Shelf& operator+=(int n);

	friend std::ostream& operator<<(std::ostream& os, const Shelf& obj);
	friend std::istream& operator>>(std::istream& is, Shelf& obj);
};

Shelf operator+(const Shelf& obj, int n);
Shelf operator+(int n, const Shelf& obj);