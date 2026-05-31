

#include <iostream>
#include "Edge.h"
using namespace std;    

Edge::Edge() : userId1(0), userId2(0), weight(1.0) {}

Edge::Edge(int userId1, int userId2, double weight)
    : userId1(userId1), userId2(userId2), weight(weight) {}

int Edge::getUserId1() const { return userId1; }
int Edge::getUserId2() const { return userId2; }
double Edge::getWeight() const { return weight; }

void Edge::setWeight(double weight) { this->weight = weight; }

void Edge::display() const {
    cout << "[Edge] " << userId1 << " <--(" << weight << ")--> " << userId2 << "\n";
}
