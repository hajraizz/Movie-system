#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>

#include "MovieAVL.h"
#include "Hashtable.h"
#include "MovieGraph.h"
#include "dataFiltering.h"

using namespace std;


//HISTORY ENTRY
struct HistoryEntry {
    string movieTitle;
    string timestamp;
    string action;

    bool operator==(const HistoryEntry& other) const {
        return movieTitle == other.movieTitle &&
            timestamp == other.timestamp &&
            action == other.action;
    }

    bool operator!=(const HistoryEntry& other) const {
        return !(*this == other);
    }
};


class User {
private:
    string username;
    string password;
    LinkedList<HistoryEntry> viewHistory;

public:
    User() : username(""), password("") {}
    User(const string& uname, const string& pass)
        : username(uname), password(pass) {
    }

    string getUsername() const { return username; }
    string getPassword() const { return password; }

    void addToHistory(const string& movieTitle, const string& action) {
        HistoryEntry entry;  // create new entry for history
        entry.movieTitle = movieTitle;
        entry.action = action;

        // timestamp
        time_t now = time(nullptr);
        char buffer[26];
        ctime_s(buffer, sizeof(buffer), &now); 
        string ts(buffer); 
        if (!ts.empty() && ts.back() == '\n') ts.pop_back(); // removing newline caused by ctime
        entry.timestamp = ts;

        viewHistory.insertAtHead(entry);
    }


    void displayHistory() const {
        if (viewHistory.isEmpty()) {
            cout << "\nNo history.\n";
            return;
        }

        cout << "\n>>>>>>>>>>>>>>>>>>>> HISTORY for " << username << "<<<<<<<<<<<<<<<<<<<<<<<\n";
        Node<HistoryEntry>* t = viewHistory.getHead();
        int idx = 1;
        while (t) {
            cout << idx++ << ". " << t->data.movieTitle << "\n";
            cout << "   Action: " << t->data.action << "\n";
            cout << "   Time:   " << t->data.timestamp << "\n";
            cout << "-------------------------------------------------\n";
            t = t->next;
        }
    }


    void clearHistory() { //Clear History 
        while (!viewHistory.isEmpty()) {
            Node<HistoryEntry>* head = viewHistory.getHead();
            viewHistory.deleteNodeByVal(head->data);
        }
    }


    void saveHistoryToFile(const string& fileName) const {
        ofstream out(fileName, ios::app);
        if (!out.is_open()) return;

        Node<HistoryEntry>* t = viewHistory.getHead();
        while (t) {
            out << username << "|"
                << t->data.movieTitle << "|"
                << t->data.action << "|"
                << t->data.timestamp << "\n";
            t = t->next;
        }
    }
    void loadHistoryFromFile(const string& fileName) {
        ifstream in(fileName);
        if (!in.is_open()) {
            cout << "History nahi load hui.\n";
            return;
        }
        string line;
        while (getline(in, line)) {
            string fields[4]; // username,movieTitle,action, timestamp
            int f = 0; // field index
            string tmp = "";
            for (int i = 0; i <= line.size(); i++) {
                char c = line[i];
                if (c == '|') {
                    fields[f++] = tmp;
                    tmp.clear();
                }
                else tmp += c;
            }
            fields[f] = tmp;

            if (fields[0] == username) {
                HistoryEntry h;
                h.movieTitle = fields[1];
                h.action = fields[2];
                h.timestamp = fields[3];
                viewHistory.insertAtEnd(h);
            }
        }
    }
};
