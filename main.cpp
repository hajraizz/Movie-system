#include<iostream>
#include<string>
#include"Manager.h"
#include "Movies.h"
using namespace std;


void showAuthMenu() {
    cout << "\n╔════════════════════════════════════════╗\n";
    cout << "║   lOGIN or SIGNUP TIME     ║\n";
    cout << "╚════════════════════════════════════════╝\n";
    cout << "  1. Login\n";
    cout << "  2. Register\n";
    cout << "  0. Exit\n";
    cout << "════════════════════════════════════════\n";
}
void clearInput() {
    cin.clear();
    while (cin.get() != '\n');  // Simple manual buffer clear
}
bool usercheck(MovieManager& mgr) {
    while (true) {
        showAuthMenu();
        cout << "Choice: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            clearInput();
            cout << "\nInvalid input!\n";
            continue;
        }
        clearInput();

        if (choice == 0) return false;

        if (choice == 1) {
            string u, p;
            cout << "\nUsername: ";
            getline(cin, u);
            cout << "Password: ";
            getline(cin, p);

            if (mgr.loginUser(u, p)) return true;
        }
        else if (choice == 2) {
            string u, p, p2;
            cout << "\nUsername: ";
            getline(cin, u);
            cout << "Password: ";
            getline(cin, p);
            cout << "Confirm: ";
            getline(cin, p2);

            if (p != p2) {
                cout << "Passwords don't match!\n";
                continue;
            }
            mgr.registerUser(u, p);
        }
       
        else {
            cout << "\nInvalid choice!\n";
        }
    }
}
void showMainMenu(const string& user) {
    cout << "\n╔════════════════════════════════════════╗\n";
    cout <<   "║               HAMS - MENU              ║\n";
    cout <<   "╚════════════════════════════════════════╝\n";
    cout << "  [User: " << user << "]\n\n";
    cout << "  1.  Search Movie\n";
    cout << "  2.  Display Movie Details\n";
    cout << "  3.  Get Recommendations\n";
    cout << "  4.  View My History\n";
    cout << "  5.  Clear My History\n";
    cout << "  6.  Logout\n";
    cout << "  0.  Exit\n";
    cout << "════════════════════════════════════════\n";
}


void handleMenu(MovieManager& mgr) {
    while (true) {
        showMainMenu(mgr.getCurrentUsername());
        cout << "Choice: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            clearInput();
            cout << "\nInvalid input!\n";
            continue;
        }
        clearInput();

        string title;
        int n;

        switch (choice) {
        case 1:
            cout << "\nMovie title: ";
            getline(cin, title);
            mgr.searchMovie(title);
            break;

        case 2:
            cout << "\nMovie title: ";
            getline(cin, title);
            mgr.displayMovie(title);
            break;

        case 3:
            cout << "\nMovie title: ";
            getline(cin, title);
            cout << "How many? ";
            cin >> n;
            clearInput();
            mgr.recommendMovies(title, n);
            break;

        case 4:
            if (mgr.isUserLoggedIn()) {
                mgr.displayUserHistory();
            }
            else {
                cout << "\nLogin required!\n";
            }
            break;

        case 5:
            if (mgr.isUserLoggedIn()) {
                mgr.clearUserHistory();
            }
            else {
                cout << "\nLogin required!\n";
            }
            break;

        case 6:
            mgr.logoutUser();
            return;

        case 0:
            return;

        default:
            cout << "\nInvalid choice!\n";
        }

        cout << "\nPress Enter...";
        cin.get();
    }
}
int main() {
        cout << "╔════════════════════════════════════════╗\n";
        cout << "║              WELCOME TO HAMS           ║\n";
        cout << "╚════════════════════════════════════════╝\n";
        cout << "Hajira & Ayna's Movie Space ";

        MovieManager mgr(500);

        cout << "\nLoading Movies...\n";
        if (!mgr.loadMoviesFromFile("movie_metadata.csv", 5000)) {
            cout << "\nError: Database not loaded!\n";
            
        }
        else {
            cout << "Loaded " << mgr.movieCount << " movies.\n";

            bool running = true;
            while (running) {
                bool proceed = usercheck(mgr); // login, register, or guest
                if (!proceed) break;

                while (true) {
                    handleMenu(mgr);
                    // If user logs out or guest chooses exit, break to auth menu
                    if (!mgr.isUserLoggedIn()) break;
                }

                cout << "\nDo you want to return to login menu? (y/n): ";
                char ch;
                cin >> ch;
                cin.ignore();
                if (ch != 'y' && ch != 'Y') running = false;
            }
            cout << "\nGoodbye!\n";
        }
        return 0;

   };