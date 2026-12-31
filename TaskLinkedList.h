#pragma once
#include "TaskNode.h"
#include <vector>
using namespace std;

class TaskLinkedList
{
private:
    TaskNode *head;
    string toLowerCase(string text);

public:
    TaskLinkedList();
    void addTask(string title, string category, int priority);
    bool removeTask(string title);
    TaskNode *searchTaskByTitle(string title);
    void searchTaskByCategory(string category);
    void displayTasks();
    ~TaskLinkedList();
    vector<const TaskNode *> searchTasksByTitle(string query);
    vector<string> getCategories();
    
};
