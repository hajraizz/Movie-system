#pragma once
#include<iostream>
#include"ActorNode.h"
struct CoActor {
    string name;
    int weight; // number of movies together
    CoActor() : name(""), weight(0) {}
    CoActor(const string& n, int w) : name(n), weight(w) {}
};