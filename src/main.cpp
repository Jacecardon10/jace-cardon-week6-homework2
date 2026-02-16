#include <iostream> 
#include <string> 
#include <random> 
#include <vector>
#include <algorithm>
#include "Vial.h" 

using namespace std;

int main() {

	cout << "Welcome to the Vial Game!" << endl;

	random_device rd;

	mt19937 gen(rd());

	uniform_int_distribution<> dist(0, 25); 

	vector<Vial> vials(6);

	vector<char> letters = {
		'A', 'A', 'A', 'A',
		'B', 'B', 'B', 'B',
		'C', 'C', 'C', 'C',
		'D', 'D', 'D', 'D'
	};

	// Shuffle the letters
	shuffle(letters.begin(), letters.end(), gen);

	// Distribute the letters to the first four vials
	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 4; ++j) {
			vials[i].addLetter(letters[i * 4 + j]);
		}
	}


	while (true) {

		for (int i = 0; i < 6; ++i) {

			cout << "Vial " << i + 1 << ": ";

			vials[i].display();

		}

		int completeCount = 0;

		for (int i = 0; i < 6; ++i) {
			if (vials[i].isComplete()) {
				completeCount++;
			}
		}

		if (completeCount == 4) {
			cout << "Congratulations! You've won!" << endl;
			break;
		}

		
		int src = 0;
		int dest = 0;

		cout << "Which vial do you want to transfer from? (1-6, 0 to quit): ";
		cin >> src;
		
		if (!cin) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Invalid input. Please enter a number between 1 and 6." << endl;
			continue;
		}

		if (src == 0) {
			cout << "Thanks for playing!" << endl;
			break;
		}

		if (src < 1 || src > 6) {
			cout << "Invalid vial number. Please enter a number between 1 and 6." << endl;
			continue;
		}

		cout << "Which vial do you want to transfer to? (1-6): ";
		cin >> dest;

		if (!cin) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Invalid input. Please enter a number between 1 and 6." << endl;
			continue;
		}

		if (dest < 1 || dest > 6 || dest == src) {
			cout << "Invalid vial number. Please enter a number between 1 and 6, and it cannot be the same as the source vial." << endl;
			continue;
		}

		bool success = vials[src - 1].transfer(vials[dest - 1]);

		if (success) {
			cout << "Transfer successful!" << endl;
		} else {
			cout << "Invalid transfer. Please try again." << endl;
		}
	}
	return 0;
}