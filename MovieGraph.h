#pragma once

#include <iostream>
#include "linkedlist.h"
#include "MovieNode.h"
using namespace std;

//priority Q Node for Dijkstra
struct PQNode {
    int movieId;
    int weight; //Based on weight
    PQNode* next;

    PQNode(int id, int c) {
        movieId = id;
        weight = c;
        next = nullptr;
    }
};

//priority Q using min-heap 
class PriorityQueue {
private:
    PQNode* head;

public:
    PriorityQueue() {
        head = nullptr;
    }

    ~PriorityQueue() {
        while (!isEmpty()) {
            pop();
        }
    }
    void push(int movieId, int weight) {
        PQNode* nn = new PQNode(movieId, weight);
        //inserting in order->min pehlay
        if (head == nullptr || weight < head->weight) {
            nn->next = head;
            head = nn;
        }
        else {
            PQNode* curr = head;
            while (curr->next != nullptr && curr->next->weight < weight) {
                curr = curr->next;
            }
            nn->next = curr->next;
            curr->next = nn;
        }
    }

    int pop() {
        if (isEmpty())
            return -1;
        PQNode* temp = head;
        int id = head->movieId;
        head = head->next;
        delete temp;
        return id;
    }

    bool isEmpty() {
        return head == nullptr;
    }
};

//weight is assigned as actors+genres that are same same
struct Edge {
    int targetMovieId;
    int weight;  //lower->better connection
    int sharedActors;
    int sharedGenres;
    Edge* next;

    Edge(int id) {
        targetMovieId = id;
        weight = 0;
        sharedActors = 0;
        sharedGenres = 0;
        next = nullptr;
    }
};

class MovieGraph {
private:
    int maxMovies;
    Edge** adj;          //edge lists ki array
    MovieNode** movieNodes;  //reference to actual movie nodes

    //more similarity  means lower weight because djikstra hheh
    int calWeight(int sharedActors, int sharedGenres) {
        int totalShared = sharedActors + sharedGenres;
        if (totalShared == 0)
            return 1000;  //returning a high weight if there is no connection at all

        //weght = 100 / (shared items)
        //more shared items -> lower weight -> better recommendation
        return 100 / totalShared;
    }

public:
    MovieGraph(int size = 5000) {
        maxMovies = size;
        adj = new Edge * [maxMovies];
        movieNodes = new MovieNode * [maxMovies];

        for (int i = 0; i < maxMovies; i++) {
            adj[i] = nullptr;
            movieNodes[i] = nullptr;
        }
    }

    ~MovieGraph() {
        for (int i = 0; i < maxMovies; i++) {
            Edge* curr = adj[i];
            while (curr != nullptr) {
                Edge* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] adj;
        delete[] movieNodes;
    }

    void addMovieNode(int id, MovieNode* node) {
        if (id >= 0 && id < maxMovies) {
            movieNodes[id] = node;
        }
    }

    //adding or updating an edge with the ulti weight wali logic
    void addEdge(int id1, int id2, int sharedActors, int sharedGenres) {
        if (id1 < 0 || id1 >= maxMovies || id2 < 0 || id2 >= maxMovies || id1 == id2) {
            return;
        }

        //updating edge id1->id2
        Edge* curr = adj[id1];
        bool found = false;

        while (curr != nullptr) {
            if (curr->targetMovieId == id2) {
                curr->sharedActors += sharedActors;
                curr->sharedGenres += sharedGenres;
                curr->weight = calWeight(curr->sharedActors, curr->sharedGenres);
                found = true;
                break;
            }
            curr = curr->next;
        }

        if (!found) {
            Edge* newEdge = new Edge(id2);
            newEdge->sharedActors = sharedActors;
            newEdge->sharedGenres = sharedGenres;
            newEdge->weight = calWeight(sharedActors, sharedGenres);
            newEdge->next = adj[id1];
            adj[id1] = newEdge;
        }

        //updating edge id2->id1 
        //plus its an undirected graph
        curr = adj[id2];
        found = false;

        while (curr != nullptr) {
            if (curr->targetMovieId == id1) {
                curr->sharedActors += sharedActors;
                curr->sharedGenres += sharedGenres;
                curr->weight = calWeight(curr->sharedActors, curr->sharedGenres);
                found = true;
                break;
            }
            curr = curr->next;
        }

        if (!found) {
            Edge* newEdge = new Edge(id1);
            newEdge->sharedActors = sharedActors;
            newEdge->sharedGenres = sharedGenres;
            newEdge->weight = calWeight(sharedActors, sharedGenres);
            newEdge->next = adj[id2];
            adj[id2] = newEdge;
        }
    }

    //Dijkstras algorithm idhar se agay->for better recomm
    LinkedList<int> recommendMoviesDijkstra(int startId, int maxRecs = 10) {
        LinkedList<int> recommendations;

        if (startId < 0 || startId >= maxMovies || movieNodes[startId] == nullptr) {
            return recommendations;
        }

        // Initialize distance and visited arrays
        int* distance = new int[maxMovies];
        bool* visited = new bool[maxMovies];

        for (int i = 0; i < maxMovies; i++) {
            distance[i] = INT_MAX;
            visited[i] = false;
        }

        distance[startId] = 0;
        PriorityQueue pq;
        pq.push(startId, 0);

        // Dijkstra's algorithm
        while (!pq.isEmpty()) {
            int u = pq.pop();

            if (visited[u])
                continue;
            visited[u] = true;

            Edge* edge = adj[u];
            while (edge != nullptr) {
                int v = edge->targetMovieId;
                int newDist = distance[u] + edge->weight;

                if (!visited[v] && newDist < distance[v]) {
                    distance[v] = newDist;
                    pq.push(v, newDist);
                }

                edge = edge->next;
            }
        }

        //collecting all the reachable movies with their distances 
        //excluding the start
        struct Candidate {
            int id;
            int distance;
        };

        Candidate* candidates = new Candidate[maxMovies];
        int count = 0;

        for (int i = 0; i < maxMovies; i++) {
            if (i != startId && movieNodes[i] != nullptr &&
                distance[i] != INT_MAX && distance[i] > 0) {
                candidates[count].id = i;
                candidates[count].distance = distance[i];
                count++;
            }
        }

        //sorting by distance 
        //ascending ->better recomm first
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (candidates[j].distance > candidates[j + 1].distance) {
                    Candidate temp = candidates[j];
                    candidates[j] = candidates[j + 1];
                    candidates[j + 1] = temp;
                }
            }
        }

        //top n recomm
        for (int i = 0; i < count && i < maxRecs; i++) {
            recommendations.insertAtEnd(candidates[i].id);
        }

        delete[] distance;
        delete[] visited;
        delete[] candidates;

        return recommendations;
    }

    //shortest path algo
    LinkedList<int> shortestPath(int startId, int endId) {
        LinkedList<int> path;

        if (startId < 0 || startId >= maxMovies || endId < 0 || endId >= maxMovies ||
            movieNodes[startId] == nullptr || movieNodes[endId] == nullptr) {
            return path;
        }
        int* distance = new int[maxMovies];
        int* parent = new int[maxMovies];
        bool* visited = new bool[maxMovies];

        for (int i = 0; i < maxMovies; i++) {
            distance[i] = INT_MAX;
            parent[i] = -1;
            visited[i] = false;
        }
        distance[startId] = 0;
        PriorityQueue pq;
        pq.push(startId, 0);
        while (!pq.isEmpty()) {
            int u = pq.pop();
            if (u == endId)break;
            if (visited[u])
                continue;

            visited[u] = true;

            Edge* edge = adj[u];
            while (edge != nullptr) {
                int v = edge->targetMovieId;
                int newDist = distance[u] + edge->weight;

                if (!visited[v] && newDist < distance[v]) {
                    distance[v] = newDist;
                    parent[v] = u;
                    pq.push(v, newDist);
                }

                edge = edge->next;
            }
        }

        //reconstructing the path
        if (distance[endId] != INT_MAX) {
            int curr = endId;
            while (curr != -1) {
                path.insertAtHead(curr);
                curr = parent[curr];
            }
        }

        delete[] distance;
        delete[] parent;
        delete[] visited;

        return path;
    }

    void displayStats() {
        int totalEdges = 0;
        int connectedMovies = 0;
        int totalCost = 0;
        int maxDegree = 0;
        int movieWithMaxDegree = -1;

        for (int i = 0; i < maxMovies; i++) {
            if (movieNodes[i] != nullptr) {
                int degree = 0;
                Edge* curr = adj[i];

                while (curr != nullptr) {
                    degree++;
                    totalEdges++;
                    totalCost += curr->weight;
                    curr = curr->next;
                }

                if (degree > 0) connectedMovies++;

                if (degree > maxDegree) {
                    maxDegree = degree;
                    movieWithMaxDegree = i;
                }
            }
        }

        cout << "----LOOK AT COnnection stats -----" << endl;
         cout << "Total edges: " << (totalEdges / 2) << endl;
        cout << "Connected movies: " << connectedMovies << endl;
		if (totalEdges > 0)
        cout << "Average weight per edge: " <<  (double)totalCost / totalEdges  << endl;
        cout << "Max connections: " << maxDegree << endl;
        if (movieWithMaxDegree != -1 && movieNodes[movieWithMaxDegree] != nullptr) {
            cout << "Most connected: " << movieNodes[movieWithMaxDegree]->data.movie_title << endl;
        }

    }


};
