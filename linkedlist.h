#pragma once
#include <iostream>
using namespace std;

template <typename T>
class Node {
public:
    T data;
    Node* next;

    Node(T val) {
        data = val;
        next = nullptr;
    }
};

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    int s; //size of the ll

public:
    LinkedList() {
        head = nullptr;
        s = 0;
    }

    LinkedList(const LinkedList& other) {
        head = nullptr;
        s = 0;

        Node<T>* temp = other.head;
        while (temp != nullptr) {
            insertAtEnd(temp->data);
            temp = temp->next;
        }
    }

    ~LinkedList() {
        while (head != nullptr) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
        }
        s = 0;
    }

    void insertAtEnd(T val) {
        Node<T>* nn = new Node<T>(val);
        if (head == nullptr) {
            head = nn;
        }
        else {
            Node<T>* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = nn;
        }
        s++;
    }

    void insertAtHead(T val) {
        Node<T>* nn = new Node<T>(val);
        nn->next = head;
        head = nn;
        s++;
    }

    bool search(T val) {
        Node<T>* temp = head;
        while (temp != nullptr) {
            if (temp->data == val)
                return true;
            temp = temp->next;
        }
        return false;
    }

    bool deleteNodeByVal(T val) {
        if (head == nullptr)
            return false;

        if (head->data == val) {
            Node<T>* delt = head;
            head = head->next;
            delete delt;
            s--;
            return true;
        }

        Node<T>* temp = head;
        while (temp->next != nullptr && temp->next->data != val) {
            temp = temp->next;
        }

        if (temp->next != nullptr) {
            Node<T>* delt = temp->next;
            temp->next = temp->next->next;
            delete delt;
            s--;
            return true;
        }
        return false;
    }

    void display() {
        if (head == nullptr) {
            cout << "List is empty" << endl;
            return;
        }
        Node<T>* temp = head;
        while (temp != nullptr) {
            cout << temp->data;
            if (temp->next != nullptr)
                cout << " -> ";
            temp = temp->next;
        }
        cout << endl;
    }

    int getSize() const {
        return s;
    }
    bool isEmpty() const {
        return head == nullptr;
    }
    Node<T>* getHead() const {
        return head;
    }

    void operator=(const LinkedList& other) {
        if (this == &other)
            return;
        while (head != nullptr) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
        }
        s = 0;
        Node<T>* temp = other.head;
        while (temp != nullptr) {
            insertAtEnd(temp->data);
            temp = temp->next;
        }
    }
};