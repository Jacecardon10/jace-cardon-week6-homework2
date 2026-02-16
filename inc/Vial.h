#pragma once 
#include <array> 
#include <string> 

class Vial {

private:

	std::array<char, 4> contents;

	int size;
	int filled;
	int label;

public: 
	Vial();
	void addLetter(char letter);
	void display();
	bool isComplete();
	bool transfer(Vial& destination);
};