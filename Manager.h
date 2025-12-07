#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include "Userdata.h"
#include "MovieAVL.h"
#include "Hashtable.h"
#include "MovieGraph.h"
#include "dataFiltering.h"

using namespace std;



class MovieManager {
public:
    MovieAVL movieTree;
    ActorHashtable actorTable;
    GenreHashTable genreTable;
    MovieGraph movieGraph;

    Movie* movieArray;
    int movieCount;
    int maxMovies;

    User* currentUser;
    LinkedList<User> userList;



    MovieManager(int maxSize = 5000) : movieGraph(maxSize) {
        movieArray = nullptr;
        movieCount = 0;
        maxMovies = maxSize;
        currentUser = nullptr;
        loadUsers();
    }

    ~MovieManager() {
        if (movieArray) delete[] movieArray;
        if (currentUser) {
            saveUserHistory();
            delete currentUser;
        }
    }


    void loadUsers() {
        ifstream in("users.txt");
        if (!in.is_open()) return;

        string line;
        while (getline(in, line)) {
            int pos = line.find('|');
            if (pos == -1) continue;

            string u = line.substr(0, pos);
            string p = line.substr(pos + 1);

            userList.insertAtEnd(User(u, p));
        }
    }

    void saveUsers() {
        ofstream out("users.txt");
        if (!out.is_open()) return;

        Node<User>* t = userList.getHead();
        while (t) {
            out << t->data.getUsername() << "|" << t->data.getPassword() << "\n";
            t = t->next;
        }
    }
    int countSharedActors(MovieNode* n1, MovieNode* n2) {
        int count = 0;
        Node<string>* t1 = n1->actorList.getHead();
        while (t1) {
            if (n2->actorList.search(t1->data)) count++;
            t1 = t1->next;
        }
        return count;
    }
    int countSharedGenres(MovieNode* n1, MovieNode* n2) {
        if (n1 == nullptr || n2 == nullptr) return 0;

        int count = 0;
        Node<string>* temp = n1->genreList.getHead();

        while (temp != nullptr) {
            if (n2->genreList.search(temp->data)) {
                count++;
            }
            temp = temp->next;
        }

        return count;
    }
    bool registerUser(const string& u, const string& p) {
        Node<User>* t = userList.getHead();
        while (t) {
            if (t->data.getUsername() == u) {
                cout << "Username already exists.\n";
                return false;
            }
            t = t->next;
        }

        userList.insertAtEnd(User(u, p));
        saveUsers();

        cout << "Registration successful.\n";
        return true;
    }

    bool loginUser(const string& u, const string& p) {
        Node<User>* t = userList.getHead();
        while (t) {
            if (t->data.getUsername() == u &&
                t->data.getPassword() == p) {

                if (currentUser) delete currentUser;   // fix leak

                currentUser = new User(u, p);
                currentUser->loadHistoryFromFile("history.txt");

                cout << "Login successful.\n";
                return true;
            }
            t = t->next;
        }

        cout << "Invalid credentials.\n";
        return false;
    }

    void logoutUser() {
        if (!currentUser) return;

        saveUserHistory();
        delete currentUser;
        currentUser = nullptr;

        cout << "Logged out.\n";
    }

    void saveUserHistory() {
		if (!currentUser) return;  // no user logged in
        ifstream in("history.txt");
        ofstream temp("tmp.txt");
        string line;
        while (getline(in, line)) {
            int s = currentUser->getUsername().size();
            if (line.substr(0,s ) != currentUser->getUsername())
                temp << line << "\n";
        }
        in.close(); temp.close();
        remove("history.txt");
        rename("tmp.txt", "history.txt");

        // write new one
        currentUser->saveHistoryToFile("history.txt");
    }

    // MOVIES
    


    bool loadMoviesFromFile(const string& file, int maxRows = 5000) {
        movieArray = read_data(file, maxRows, movieCount);
        if (!movieArray || movieCount == 0) return false;

        for (int i = 0; i < movieCount; i++) {
            movieTree.insert(movieArray[i]);
        }

        buildActorAndGenreTables();
        buildGraph();
        return true;
    }

    
    void buildActorAndGenreTables() {
        for (int i = 0; i < movieCount; i++) {
            Movie& m = movieArray[i];

            if (!m.actor_1_name.empty())
                actorTable.insertActor(m.actor_1_name)->addMovie(m);
            if (!m.actor_2_name.empty())
                actorTable.insertActor(m.actor_2_name)->addMovie(m);
            if (!m.actor_3_name.empty())
                actorTable.insertActor(m.actor_3_name)->addMovie(m);

            string g = "";  
            for (int j = 0; j <= m.genres.size(); j++) {
                char c = m.genres[j] ;

                if (c == '|') {
                    if (!g.empty()) {
                        genreTable.insertGenre(g)->addMovie(m);
                        g.clear();
                    }
                }
                else g += c;
            }
        }
    }

	// searching and displaying movies

    void searchMovie(const string& title) {
        MovieNode* res = movieTree.search(title);
        if (!res) {
            cout << "Movie not found.\n";
            return;
        }

        res->display();
        if (currentUser) currentUser->addToHistory(title, "searched");
    }

    void displayMovie(const string& title) {
        MovieNode* res = movieTree.search(title);
        if (!res) {
            cout << "Movie not found.\n";
            return;
        }

        res->display();
        if (currentUser) currentUser->addToHistory(title, "viewed");
    }

	//  recommendation system using Dijkstra

    void recommendMovies(const string& title, int count = 10) {
        int id = -1;
        for (int i = 0; i < movieCount; i++)
            if (movieArray[i].movie_title == title) id = i;

        if (id == -1) {
            cout << "Movie not found.\n";
            return;
        }

        LinkedList<int> rec = movieGraph.recommendMoviesDijkstra(id, count);

        Node<int>* t = rec.getHead();
        int idx = 1;

        while (t) {
            int mid = t->data;
            cout << idx++ << ". " << movieArray[mid].movie_title << "\n";

            if (currentUser)
                currentUser->addToHistory(movieArray[mid].movie_title, "recommended");

            t = t->next;
        }
    }

    // Add these methods to your MovieManager class (public section):

// Get current movie count
    int getMovieCount() const {
        return movieCount;
    }

    // Check if user is logged in
    bool isUserLoggedIn() const {
        return currentUser != nullptr;
    }

    // Get current username
    string getCurrentUsername() const {
        return currentUser ? currentUser->getUsername() : "Guest";
    }

    // Display user history
    void displayUserHistory() {
        if (!currentUser) {
            cout << "\nPlease login first!\n";
            return;
        }
        currentUser->displayHistory();
    }

    // Clear user history
    void clearUserHistory() {
        if (!currentUser) {
            cout << "\nPlease login first!\n";
            return;
        }
        currentUser->clearHistory();
        cout << "\nHistory cleared!\n";
    }

    // Add movie nodes to graph 
    void addMovieNodesToGraph() {
        for (int i = 0; i < movieCount; i++) {
            MovieNode* node = movieTree.search(movieArray[i].movie_title);
            if (node) {
                movieGraph.addMovieNode(i, node);
            }
        }
    }

    void buildGraph() {
        // First add all movie nodes to graph
        addMovieNodesToGraph();

        for (int i = 0; i < movieCount; i++) {
            MovieNode* node1 = movieTree.search(movieArray[i].movie_title);
            if (!node1) continue;

            for (int j = i + 1; j < movieCount; j++) {
                MovieNode* node2 = movieTree.search(movieArray[j].movie_title);
                if (!node2) continue;

                int sharedActors = countSharedActors(node1, node2);
                int sharedGenres = countSharedGenres(node1, node2);

                if (sharedActors > 0 || sharedGenres > 0) {
                    movieGraph.addEdge(i, j, sharedActors, sharedGenres);
                }
            }
        }
    }

    void displayAllMovies() {
        if (movieTree.isEmpty()) {
            cout << "\nNo movies in database!\n";
            return;
        }
        cout << "\n=== All Movies (Alphabetically) ===\n";
        movieTree.displayInOrder();
    }

 
    void searchActor(const string& name) {
        ActorNode* actor = actorTable.searchActor(name);
        if (!actor) {
            cout << "\nActor not found!\n";
            return;
        }
        cout << "\nActor: " << actor->ActorName << "\n";
        cout << "Movies: " << actor->getMovieCount() << "\n";
        actor->displayMovies();
    }

    void searchGenre(const string& name) {
        GenreNode* genre = genreTable.searchGenre(name);
        if (!genre) {
            cout << "\nGenre not found!\n";
            return;
        }
        cout << "\nGenre: " << genre->name << "\n";
        genre->displayMovies();
    }
};
