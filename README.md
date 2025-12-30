# Hajira-Ayna-Movies-Space
This project is a C++-based Movie Management System where user can search for any movie, actor, genre and get recommendations. It is built to demonstrate our understanding of data structures, basic algorithms, and file handling in a netflix-style application.

It is a console-based system where no STL was used.

The system stores, manages, and analyzes movie data using AVL Trees, Hash Tables, Graphs, and Linked Lists.

## Key Objectives

Apply core data structures in a real-world scenario

Avoid unnecessary libraries

Emphasize logic building, and structure

Practice modular programming with header files

## Data Structures Used

### AVL Tree

Stores movies for fast searching and balanced access

### Hash Table

Indexing and quick lookups

### Graph

Represents relationships (e.g., actors, genres, recommendations)

### Linked List

Priority queues and traversal support

### Custom Priority Queue

Used for algorithms like Dijkstra (no STL heap)

## Features

Load movie data from file

Log-In ans Sign-up feature

Search movies by title, genre, or actor (though not thorughly implemented in main but it can be easily done bby calling functions from the manager)

Store and retrieve user history

Recommend movies using graph-based logic

Priority-based traversal for weighted paths

Modular and extendable design

## Future Improvements

Better recommendation logic

GUI integration (SFML / frontend layer)

Improved dataset normalization

Performance tuning for large datasets

##  Project Structure

Movie-Management-System/

├── src/

│   └── dataset.csv

│   └── netflix-sound.wav

├── report/

│   └── Movie_Management_System_Report.pdf

├── main.cpp

├── Userdata.h

├── MovieAVL.h

├── Hashtable.h

├── MovieGraph.h

├── linkedlist.h

├── dataFiltering.h

├── Movies.h

├── README.md



# How to Run

## Clone the repository

git clone https://github.com/your-username/movie-management-system.git 


## Compile

g++ main.cpp -o movieSystem


## Run

./movieSystem
