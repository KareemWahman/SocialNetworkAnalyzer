
#pragma once

class Edge {
private:
    int userId1;
    int userId2;
    double weight;  

public:
    Edge();
    Edge(int userId1, int userId2, double weight = 1.0);

    int getUserId1() const;
    int getUserId2() const;
    double getWeight() const;

    void setWeight(double weight);

    void display() const;
};
