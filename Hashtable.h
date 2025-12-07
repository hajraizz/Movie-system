#pragma once
#include <iostream>
#include <string>
#include "linkedlist.h"
#include "Movies.h"
#include "MovieNode.h"
#include "ActorNode.h"
#include "GenreNode.h"
using namespace std;

class ActorHashtable {
public:
	static const int tableSize = 1499;
	ActorNode* table[tableSize];

	int hashFunction(const string& key) {
		int hash = 0;
		int n = key.length();
		for (int i = 0; i < n; i++) {
			hash = (hash + key[i]) % tableSize;
		}
		return hash % tableSize;
	}

	ActorHashtable() {
		for (int i = 0; i < tableSize; i++) {
			table[i] = nullptr;
		}
	}

	~ActorHashtable() {
		for (int i = 0; i < tableSize; i++) {
			ActorNode* curr = table[i];
			while (curr != nullptr) {
				ActorNode* toDelete = curr;
				curr = curr->next;
				delete toDelete;
			}
		}
	}

	ActorNode* insertActor(const string& name) {
		int index = hashFunction(name);
		ActorNode* nn = new ActorNode(name);

		if (table[index] == nullptr) { //first entry 
			table[index] = nn;
		}
		else {
			ActorNode* curr = table[index];
			ActorNode* prev = nullptr;
			while (curr != nullptr) {
				if (curr->ActorName == name) {
					delete nn; // Actor already exists
					return curr;
				}
				prev = curr;
				curr = curr->next;
			}
			prev->next = nn;
		}
		return nn;
	}

	ActorNode* searchActor(const string& name) {
		int index = hashFunction(name);
		ActorNode* curr = table[index];
		while (curr != nullptr) {
			if (curr->ActorName == name) {
				return curr;
			}
			curr = curr->next;
		}
		return nullptr; // Actor not found
	}


	void displayActorsOnIndex(int index) {
		if (index < 0 || index >= tableSize) {
			cout << "Index out of bounds." << endl;
			return;
		}
		ActorNode* curr = table[index];
		if (curr == nullptr) {
			cout << "No actors at " << index << endl;
			return;
		}
		cout << "Actors at index " << index << ":" << endl;
		while (curr != nullptr) {
			cout << "- " << curr->ActorName << endl;
			curr = curr->next;
		}
	}

	void displayAllActors() {
		for (int i = 0; i < tableSize; i++) {
			ActorNode* curr = table[i];
			if (curr != nullptr) {
				cout << "Index " << i << ":" << endl;
				while (curr != nullptr) {
					cout << "- " << curr->ActorName << endl;
					curr = curr->next;
				}
			}
		}
	}
	void displayMaxChain() {
		int maxl = 0;
		int indx = -1;
		for (int i = 0; i < tableSize; i++)
		{
			int count = 0;
			ActorNode* temp = table[i];
			while (temp != nullptr) {
				count++;
				temp = temp->next;
			}
			if (count > maxl) {
				maxl = count;
				indx = i;
			}
		}
		cout << "Maximum chain length is at index " << indx << " with length " << maxl << endl;
		ActorNode* temp = table[indx];
		/*while (temp != nullptr) {
			cout << "- " << temp->ActorName << endl;
			temp = temp->next;
		}*/
		if (indx != -1) {
			ActorNode* temp = table[indx];
			while (temp != nullptr) {
				cout << "- " << temp->ActorName << endl;
				temp = temp->next;
			}
		}
	}
};


class GenreHashTable {
public:
	static const int tableSize = 499;
	GenreNode* table[tableSize];

	GenreHashTable() {
		for (int i = 0; i < tableSize; i++) {
			table[i] = nullptr;
		}
	}

	~GenreHashTable() {
		for (int i = 0; i < tableSize; i++) {
			GenreNode* curr = table[i];
			while (curr != nullptr) {
				GenreNode* toDelete = curr;
				curr = curr->next;
				delete toDelete;
			}
		}
	}

	int hashFunction(string key) {
		int hash = 0;
		int n = key.length();
		for (int i = 0; i < n; i++) {
			hash = (hash + key[i]) % tableSize;
		}
		return hash % tableSize;
	}

	GenreNode* insertGenre(const string& name) {
		int index = hashFunction(name);
		GenreNode* nn = new GenreNode(name);
		if (table[index] == nullptr) { //first entry 
			table[index] = nn;
		}
		else {
			GenreNode* curr = table[index];
			GenreNode* prev = nullptr;
			while (curr != nullptr) {
				if (curr->name == name) {
					delete nn; // Genre already exists
					return curr;
				}
				prev = curr;
				curr = curr->next;
			}
			prev->next = nn;
		}
		return nn;
	}

	GenreNode* searchGenre(const string& name) {
		int index = hashFunction(name);
		GenreNode* curr = table[index];
		while (curr != nullptr) {
			if (curr->name == name) {
				return curr;
			}
			curr = curr->next;
		}
		return nullptr; // Genre not found
	}

	void displayGenresOnIndex(int index) {
		if (index < 0 || index >= tableSize) {
			cout << "Index out of bounds." << endl;
			return;
		}
		GenreNode* curr = table[index];
		if (curr == nullptr) {
			cout << "No genres at " << index << endl;
			return;
		}
		cout << "Genres at index " << index << ":" << endl;
		while (curr != nullptr) {
			cout << "- " << curr->name << endl;
			curr = curr->next;
		}
	}

	void displayAllGenres() {
		for (int i = 0; i < tableSize; i++) {
			GenreNode* curr = table[i];
			if (curr != nullptr) {
				cout << "Index " << i << ":" << endl;
				while (curr != nullptr) {
					cout << "- " << curr->name << endl;
					curr = curr->next;
				}
			}
		}
	}
};