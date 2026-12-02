#ifndef LOADER_H
#define LOADER_H

class Loader {
private:
	const int id;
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
	Loader(const Loader& other);
	// 13 ->
	Loader(Loader&& other) noexcept;
	// 13 <-

	~Loader();

	int getId() const;
	int getStrength() const;
	int getBoxesCarried() const;
	bool isTired() const;
	int getNote() const;
	bool isMovedFrom() const; // 13 <-

	// 13 ->
	static int getCopyCount();
	static int getMoveCount();
	static void resetCounters();
	// 13 <-

	void print() const;

	bool hasSameId(const Loader& other) const;

	void setStrength(int _strength);
	void setNote(int _note);
};

#endif