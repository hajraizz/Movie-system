#pragma once
#include<iostream>
#include "MovieAVL.h"
#include "MovieNode.h"
using namespace std;

class ActorNode {

public:
	string ActorName;
	LinkedList<Movie> movieList;  // linked list of movies of this actor 
	ActorNode* next;

	ActorNode() {
		ActorName = "";
		next = nullptr;
	}

	ActorNode(string name) {
		ActorName = name;
		next = nullptr;
	}

	string getName() {
		return ActorName;
	}

	LinkedList<Movie> getMovieRoot() {
		return movieList;
	}

	//to add movie to actor's movie list
	void addMovie(const Movie& m) {

		if (movieList.isEmpty()) {
			movieList.insertAtHead(m);
		}
		else {
			if (m.title_year > movieList.getHead()->data.title_year)
				//If movie released year is greater than head movie year, insert at head 
				//(Hajira ka featue heheehe BST without a bt type thing)
				movieList.insertAtHead(m);
			else
				movieList.insertAtEnd(m);
		}
	}

	void displayMovies() {
		if (movieList.isEmpty()) {
			cout << "No movies found for actor: " << ActorName << endl;
			return;
		}
		cout << "Movies of actor: " << ActorName << endl;
		movieList.display();
	}

	LinkedList<string> getAllcoActors() {
		LinkedList<string> coActorList;
		Node<Movie>* temp = movieList.getHead();

		while (temp != nullptr) {
			const Movie& m = temp->data;
			// Check actor 1
			if (!m.actor_1_name.empty())
				if (m.actor_1_name != ActorName && !coActorList.search(m.actor_1_name)) {
					//if not the same actor and not already in list
					coActorList.insertAtEnd(m.actor_1_name);
				}
			// Check actor 2
			if (!m.actor_2_name.empty() && m.actor_2_name != ActorName && !coActorList.search(m.actor_2_name)) {
				coActorList.insertAtEnd(m.actor_2_name);
			}
			// Check actor 3
			if (!m.actor_3_name.empty() && m.actor_3_name != ActorName && !coActorList.search(m.actor_3_name)) {
				coActorList.insertAtEnd(m.actor_3_name);
			}
			temp = temp->next;
		}
		return coActorList;
	}
private:
	LinkedList<string> getcoActor(Movie& m) {
		LinkedList<string> ActorList;
		if (!m.actor_1_name.empty())
			if (m.actor_1_name != ActorName && !ActorList.search(m.actor_1_name)) {
				//if not the same actor and not already in list
				ActorList.insertAtEnd(m.actor_1_name);
			}
		if (!m.actor_2_name.empty() && m.actor_2_name != ActorName && !ActorList.search(m.actor_2_name)) {
			ActorList.insertAtEnd(m.actor_2_name);
		}
		if (!m.actor_3_name.empty() && m.actor_3_name != ActorName && !ActorList.search(m.actor_3_name)) {
			ActorList.insertAtEnd(m.actor_3_name);
		}
		return ActorList;
	}
	//side note: I am so dumb I copied this function from above lmao but changed coActorList to ActorList because I used it linkedlist creation but uss ek ko badalne ki jagah sabko badal diya haha oops


public:
	LinkedList<string> getcoActor(string title) {
		Node<Movie>* temp = movieList.getHead();
		//If movie with given title is found, get its co-actors
		while (temp != nullptr) {
			if (temp->data.movie_title == title) {
				return getcoActor(temp->data);
			}
			temp = temp->next;
		}
		return LinkedList<string>(); // return empty list if movie not found
	}

	void displayCoActors() {
		cout << "===============================" << endl;
		cout << "Co-actors of " << ActorName << ":" << endl;
		LinkedList<string> coActors = getAllcoActors();
		Node<string>* temp = coActors.getHead();
		int count = 1;

		while (temp != nullptr) {
			cout << count++ << ". " << temp->data << endl;
			temp = temp->next;
		}

		if (count == 1) {
			cout << "  No co-actors found." << endl;
		}
		cout << "===============================" << endl;
	}

	int getMovieCount() {
		return movieList.getSize();
	}

	bool isAppeared(string title) {
		if (movieList.isEmpty()) return false;
		Node<Movie>* temp = movieList.getHead();
		while (temp != nullptr) {
			if (temp->data.movie_title == title) {
				return true;
			}
			temp = temp->next;
		}
		return false;
	}
};