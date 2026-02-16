#include "Vial.h" 
#include <iostream> 
#include <algorithm> 

using namespace std;

Vial::Vial(){
		size = 4;
		filled = 0;
		label = 0;
	for (int i = 0; i < 4; ++i) {
			contents[i] = '\0';
		}
	}

void Vial::display() {
	cout << "[ ";
	for (int i = 0; i < filled; i++) {
		cout << contents[i] << " ";
	}
	cout << "]" << endl;
}

bool Vial::isComplete() {
	return filled == 4 &&
		contents[0] == contents[1] &&
		contents[1] == contents[2] &&
		contents[2] == contents[3];
}


bool Vial::transfer(Vial& destination) {
	if (filled == 0) return false;
	if (destination.filled >= destination.size) return false;
	
	char topLetter = contents[filled - 1];

	int srcCount = 1;

	for (int i = filled - 2; i >= 0; --i) {

		if (contents[i] == topLetter) srcCount++;

		else break;
	}

	if (destination.filled > 0) {

		char destTop = destination.contents[destination.filled - 1];

		if (destTop != topLetter) return false;

	}

	int destSpace = destination.size - destination.filled;

	int pourCount = std::min(srcCount, destSpace);

	for (int i = 0; i < pourCount; ++i) {

		destination.contents[destination.filled + i] = topLetter;

	}

	destination.filled += pourCount;

	for (int i = 0; i < pourCount; ++i) {

		contents[filled - 1 - i] = '\0';

	}
	filled -= pourCount;
	return true;
}
void Vial::addLetter(char letter) {

	if (filled < size) {

		contents[filled] = letter;

		filled++;

	}
}