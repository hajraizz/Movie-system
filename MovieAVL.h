#pragma once

#include <iostream>
#include <string>
#include "MovieNode.h" 
using namespace std;

class MovieAVL {
private:
    MovieNode* root;

    int getHeight(MovieNode* node) {
        if (node == nullptr)
            return 0;
        return node->height;
    }

    int getBalance(MovieNode* node) {
        if (node == nullptr)
            return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    MovieNode* rightRotate(MovieNode* y) {
        MovieNode* x = y->left;
        MovieNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        //heights update
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));

        return x;
    }

    MovieNode* leftRotate(MovieNode* x) {
        MovieNode* y = x->right;
        MovieNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        //heights update
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));

        return y;
    }

    MovieNode* insertRec(MovieNode* node, MovieNode* nn) {
        if (node == nullptr) {
            return nn;
        }

        const string& key = nn->data.movie_title;
        const string& cur = node->data.movie_title;

        //insertion by title
        if (key < cur) {
            node->left = insertRec(node->left, nn);
        }
        else if (key > cur) {
            node->right = insertRec(node->right, nn);
        }
        else {
            return node;
        }

        //height update
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));

        //balancing factor
        int balance = getBalance(node);

        //LL
        if (balance > 1 && key < node->left->data.movie_title) {
            return rightRotate(node);
        }

        //RR
        if (balance < -1 && key > node->right->data.movie_title) {
            return leftRotate(node);
        }

        //LR
        if (balance > 1 && key > node->left->data.movie_title) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        //RL
        if (balance < -1 && key < node->right->data.movie_title) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    //nodewith min value->leftmost
    MovieNode* minValueNode(MovieNode* node) {
        MovieNode* current = node;
        while (current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    MovieNode* deleteRec(MovieNode* node, const string& title) {
        //tree empty
        if (node == nullptr) {
            return node;
        }

        const string& cur = node->data.movie_title;

        //searching
        if (title < cur) {
            node->left = deleteRec(node->left, title);
        }
        else if (title > cur) {
            node->right = deleteRec(node->right, title);
        }
        else {
            //mil gi so now deleting it

            //c1: 1 or no children
            if (node->left == nullptr || node->right == nullptr) {
                MovieNode* temp;

                if (node->left) {
                    temp = node->left;
                }
                else {
                    temp = node->right;
                }

                //no child
                if (temp == nullptr) {
                    temp = node;
                    node = nullptr;
                }
                else {
                    //one child->copying data
                    node->data = temp->data;
                    node->actorList = temp->actorList;  
                    node->genreList = temp->genreList;
                    node->height = temp->height;
                }

                delete temp;
            }
            else {
                // Ca2: 2 children
                //inorder successor
                MovieNode* temp = minValueNode(node->right);

                node->data = temp->data;
                node->actorList = temp->actorList;
                node->genreList = temp->genreList;

                node->right = deleteRec(node->right, temp->data.movie_title);
            }
        }

        //if only 1 node in tree
        if (node == nullptr) {
            return node;
        }

        //updating height
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));

        //balancing factor
        int balance = getBalance(node);

        //LL
        if (balance > 1 && getBalance(node->left) >= 0) {
            return rightRotate(node);
        }

        //LR
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        //RR
        if (balance < -1 && getBalance(node->right) <= 0) {
            return leftRotate(node);
        }

        //RL
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    MovieNode* searchRec(MovieNode* node, const string& title) {
        if (node == nullptr)
            return nullptr;

        const string& cur = node->data.movie_title;

        if (title == cur)
            return node;
        else if (title < cur)
            return searchRec(node->left, title);
        else return
            searchRec(node->right, title);
    }

    void inorderRec(MovieNode* node) {
        if (node == nullptr)
            return;
        inorderRec(node->left);
        node->display();
        inorderRec(node->right);
    }

    void destroyRec(MovieNode* node) {
        if (node == nullptr)
            return;
        destroyRec(node->left);
        destroyRec(node->right);
        delete node;
    }

public:
    MovieAVL() {
        root = nullptr;
    }

    ~MovieAVL() {
        destroyRec(root);
        root = nullptr;
    }

    //movie node created + inserting that movie node
    void insert(const Movie& m) {
        MovieNode* nn = new MovieNode(m);
        root = insertRec(root, nn);
    }

    //if movie node is alreday created elsewhere
    void insertNode(MovieNode* node) {
        if (node == nullptr)
            return;
        root = insertRec(root, node);
    }

    bool deleteMovie(const string& title) {
        //ifmovie not present
        if (search(title) == nullptr) {
            return false;
        }
        root = deleteRec(root, title);
        return true;
    }

    MovieNode* search(const string& title) {
        return searchRec(root, title);
    }

    void displayInOrder() {
        inorderRec(root);
    }

    bool isEmpty() {
        return root == nullptr;
    }

    MovieNode* getRoot() {
        return root;
    }
};