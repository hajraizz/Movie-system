#pragma once

#include <iostream>
#include <string>
#include "Movies.h"
#include "linkedList.h"
using namespace std;

class MovieNode {
public:
    Movie data;                    //complete data of the movie
    MovieNode* left;
    MovieNode* right;
    int height;

    // Indexed attributes
    LinkedList<string> actorList;  //names of the 3 actors in proper sequence
    LinkedList<string> genreList;  //genres in order

    MovieNode(const Movie& m) : actorList(), genreList() {

        data = m;
        left = nullptr;
        right = nullptr;
        height = 1;

        //actor listfilling
        addActor(m.actor_1_name);
        addActor(m.actor_2_name);
        addActor(m.actor_3_name);

        //splitting genres by |
        addGenres(m.genres);
    }

    //extra->will remove it later
    void display() const {
        display_movie(data);
    }

private:
    //filling names
    void addActor(const string& name) {
        if (name.size() == 0)
            return;

        //to avoid dups
        if (!actorList.search(name)) {
            actorList.insertAtEnd(name);
        }
    }

    //splitting + filling ganres
    void addGenres(const string& genresStr) {
        string curr = "";
        for (int i = 0; i <= (int)genresStr.size(); i++) {
            char c;
            if (i < (int)genresStr.size())
                c = genresStr[i];
            else
                c = '|';

            if (c == '|') {
                string fin = spacesRemov(curr);
                if (fin.size() > 0 && !genreList.search(fin)) {
                    genreList.insertAtEnd(fin);
                }
                curr = "";
            }
            else {
                curr += c;
            }
        }
    }

    //to remove spaces
    string spacesRemov(const string& s) {
        int strt = 0;
        int end = (int)s.size() - 1;

        while (strt <= end &&
            (s[strt] == ' ' || s[strt] == '\t' || s[strt] == '\n' || s[strt] == '\r')) {
            strt++;
        }
        while (end >= strt &&
            (s[end] == ' ' || s[end] == '\t' || s[end] == '\n' || s[end] == '\r')) {
            end--;
        }

        if (strt > end)
            return "";
        return s.substr(strt, end - strt + 1);
    }
};