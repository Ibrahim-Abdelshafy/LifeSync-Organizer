#pragma once
#include <string>
#include <vector>

using namespace std;

class Stack {
private:
    vector<string> stack;
public:
    void push(string content);
    string pop();
    string top();
    bool isEmpty();
};