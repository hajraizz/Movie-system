#include<iostream>
#include<string>
#include"Manager.h"
#include "Movies.h"
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "Winmm.lib")
using namespace std;
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"


void showAuthMenu() {
    cout << RED"\n╔════════════════════════════════════════╗\n";
    cout << YELLOW"║   lOGIN or SIGNUP TIME     ║\n";
    cout << RED"╚════════════════════════════════════════╝\n";
    cout << RED"  1. Login\n";
    cout << RED"  2. Register\n";
    cout << RED"  0. Exit\n";
    cout << RED"════════════════════════════════════════\n";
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
    cout << MAGENTA "\n╔════════════════════════════════════════╗\n";
    cout << MAGENTA"║               "; 
    cout << YELLOW  "HAMS - MENU              ║\n";
    cout << MAGENTA"╚════════════════════════════════════════╝\n" RESET;
    cout << CYAN "  [User: " << user << "]\n\n" RESET;
    cout << GREEN "  1.  Search Movie\n";
    cout << GREEN "  2.  Display Movie Details\n";
    cout << GREEN "  3.  Get Recommendations\n";
    cout << GREEN "  4.  View My History\n";
    cout << GREEN "  5.  Clear My History\n";
    cout << GREEN "  6.  Search Actor\n";
    cout << GREEN "  7.  Search Genre\n";
    cout << GREEN "  8.  Display All Movies\n";
    cout << GREEN "  9.  Logout\n";
    cout << GREEN "  0.  Exit\n" RESET;
    cout << YELLOW "════════════════════════════════════════\n" RESET;
    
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

        string title, name;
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
            mgr.displayUserHistory();
            break;

        case 5:
            mgr.clearUserHistory();
            break;

        case 6:
            cout << "\nActor name: ";
            getline(cin, name);
            mgr.searchActor(name);
            break;

        case 7:
            cout << "\nGenre name: ";
            getline(cin, name);
            mgr.searchGenre(name);
            break;

        case 8:
            mgr.displayAllMovies();
            break;

        case 9:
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
    PlaySound(TEXT("intro.wav"), NULL, SND_FILENAME | SND_ASYNC);

        cout << BLUE"╔════════════════════════════════════════╗\n";
        cout << BLUE "║              WELCOME TO HAMS           ║\n";
        cout << BLUE "╚════════════════════════════════════════╝\n";
        cout << CYAN "Hajira & Ayna's Movie Space ";

        MovieManager mgr(5000);

        cout << GREEN "\nLoading Movies...\n";
        if (!mgr.loadMoviesFromFile("movie_metadata.csv", 500)) {
            cout << RED"\nError: Database not loaded!\n";
            
        }
        else {
            cout << RED "Loaded " << mgr.movieCount << " movies.\n";

            bool running = true;
            while (running) {
                bool proceed = usercheck(mgr); // login, register, or guest
                if (!proceed) break;

                while (true) {
                    handleMenu(mgr);
                    // If user logs out or guest chooses exit, break to auth menu
                    if (!mgr.isUserLoggedIn()) break;
                }

                cout << GREEN "\nDo you want to return to login menu? (y/n): ";
                char ch;
                cin >> ch;
                cin.ignore();
                if (ch != 'y' && ch != 'Y') running = false;
            }
            cout << "\nGoodbye! :) hams WILL MISS YOU\n";
        }
        return 0;

   };