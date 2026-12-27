#ifndef LOADER_H
#define LOADER_H
#include <iostream>

class Loader {
private:
	int id;
	int strength;
	int boxesCarried;
	bool tired;
	int* note;

	// 13 ->
	static int copyCount;
	static int moveCount;
	// 13 <-

	void showInfo(const char* info) const;

public:
	Loader();
	Loader(int _id);
	Loader(int _id, int _strength, int _boxesCarried, bool _tired);

	// 5 ->
	~Loader();
	Loader(const Loader& other);
	Loader& operator=(const Loader& rhs);
	Loader(Loader&& other) noexcept;
	Loader& operator=(Loader&& rhs) noexcept;

	int getId() const;
	int getStrength() const;
	int getBoxesCarried() const;
	bool isTired() const;
	int getNote() const;
	bool isMovedFrom() const;

	// 13 ->
	static int getCopyCount();
	static int getMoveCount();
	static void resetCounters();
	// 13 <-

	void print() const;

	bool hasSameId(const Loader& other) const;

	void setStrength(int _strength);
	void setNote(int _note);

	friend std::ostream& operator<<(std::ostream& os, const Loader& obj);
	friend bool operator==(const Loader& lhs, const Loader& rhs);

	bool operator!() const;
};
bool operator!=(const Loader& lhs, const Loader& rhs);
bool operator<(const Loader& lhs, const Loader& rhs);

#endif