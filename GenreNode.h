#pragma once
#include <iostream>
#include <string>
#include "linkedlist.h"
#include "Movies.h"
#include "MovieNode.h"
using namespace std;

class GenreNode {
public:
	string name;
	LinkedList<Movie> movies;
	GenreNode* next;
	GenreNode() {
		name = "";
		next = nullptr;
	}
	GenreNode(string genreName) {
		name = genreName;
		next = nullptr;
	}
	void addMovie(const Movie& m) {
		if (movies.isEmpty()) {
			movies.insertAtHead(m);
		}
		else {
			if (m.title_year > movies.getHead()->data.title_year)
				//If movie released year is greater than head movie year, insert at head 
				movies.insertAtHead(m);
			else
				movies.insertAtEnd(m);
		}
	}
	void displayMovies() {
		if (movies.isEmpty()) {
			cout << "No movies found for genre: " << name << endl;
			return;
		}
		cout << "Movies of genre: " << name << endl;
		movies.display();
	}
	LinkedList<string> getAllcoGenres() {
		Node<Movie>* temp = movies.getHead();
		LinkedList<string> coGenreList;

		while (temp != nullptr) {
			string genresStr = temp->data.genres;
			string curr = "";
			for (int i = 0; i <= genresStr.length(); i++) {
				char c;

				if (i < genresStr.length()) {
					c = genresStr[i];
				}
				else {
					c = '|';
				}

				if (c == '|') {
					int start = 0, end = curr.length() - 1;
					while (start <= end && (curr[start] == ' ' || curr[start] == '\t'))
						start++;
					while (end >= start && (curr[end] == ' ' || curr[end] == '\t'))
						end--;

					if (start <= end) {
						string genre = curr.substr(start, end - start + 1);
						if (genre != name && !coGenreList.search(genre)) {
							coGenreList.insertAtEnd(genre);
						}
					}
					curr = "";
				}
				else {
					curr += c;
				}
			}
			temp = temp->next;
		}
		return coGenreList;
	}
	void display() {
		cout << "Genre: " << name << endl;
		movies.display();
	}

	void displayTopMovies(int n) {
		if (movies.isEmpty()) {
			cout << "No movies found for genre: " << name << endl;
			return;
		}

		int count = movies.getSize();
		Movie* topMovies = new Movie[count];
		Node<Movie>* temp = movies.getHead();
		int i = 0;

		while (temp != nullptr) {
			topMovies[i] = temp->data;
			i++;
			temp = temp->next;
		}
		//sorting movies using bubble sort based on imdb score->descending
		for (int i = 0; i < count - 1; i++) {
			for (int j = 0; j < count - i - 1; j++) {
				double score1;
				if (topMovies[j].imdb_score.empty()) {
					score1 = 0.0;
				}
				else {
					score1 = stod(topMovies[j].imdb_score);
				}
				double score2;
				if (topMovies[j + 1].imdb_score.empty()) {
					score2 = 0.0;
				}
				else {
					score2 = stod(topMovies[j + 1].imdb_score);
				}

				if (score1 < score2) {
					Movie temp = topMovies[j];
					topMovies[j] = topMovies[j + 1];
					topMovies[j + 1] = temp;
				}
			}
		}
		cout << "Top " << n << " movies in '" << name << "' by IMDB score:" << endl;
		for (int i = 0; i < n; i++) {
			display_movie(topMovies[i]);
		}

		delete[] topMovies;

	}

};