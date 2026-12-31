#pragma once
#include <iostream>

using namespace std;

class TaskNode
{
public:
    string taskTitle;
    string category;
    int priority;
    TaskNode *next;
    TaskNode(string Title, string catg, int pri)
    {
        taskTitle = Title;
        category = catg;
        priority = pri;
        next = nullptr;
    }
};