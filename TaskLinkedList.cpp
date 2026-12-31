#include "TaskLinkedList.h"
#include <iostream>
#include <cctype>
#include <algorithm>

string TaskLinkedList::toLowerCase(string text)
{
    for (char &c : text)
    {
        c = tolower(static_cast<unsigned char>(c));
    }

    return text;
}

TaskLinkedList::TaskLinkedList()
{
    head = nullptr;
}

void TaskLinkedList::addTask(string title, string category, int priority)
{
    TaskNode *newNode = new TaskNode(title, category, priority);
    TaskNode *current = head;
    if (head == nullptr)
    {
        head = newNode;
        return;
    }
    if (newNode->priority < head->priority)
    {
        newNode->next = head;
        head = newNode;
        return;
    }
    while (current->next != nullptr && current->next->priority <= newNode->priority)
    {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
}

bool TaskLinkedList::removeTask(string title)
{
    TaskNode *rmv = head;
    if (head == nullptr)
    {
        return false;
    }

    if (head->taskTitle == title)
    {
        head = head->next;
        delete rmv;
        return true;
    }

    while (rmv->next != nullptr && rmv->next->taskTitle != title)
    {
        rmv = rmv->next;
    }

    if (rmv->next == nullptr)
    {
        return false;
    }
    TaskNode *target = rmv->next;
    rmv->next = target->next;
    delete target;
    return true;
}

TaskNode *TaskLinkedList::searchTaskByTitle(string title)
{
    TaskNode *search = head;

    while (search != nullptr)
    {
        if (search->taskTitle == title)
        {
            return search;
        }
        else
        {
            search = search->next;
        }
    }

    return nullptr;
}

void TaskLinkedList::searchTaskByCategory(string category)
{
    TaskNode *searchCat = head;
    bool found = false;

    while (searchCat != nullptr)
    {

        if (searchCat->category == category)
        {
            if (!found)
            {
                cout << "\n----- Tasks in category: " << category << " -----\n"
                     << endl;
                found = true;
            }
            cout << "[" << searchCat->priority << "] "
                 << searchCat->taskTitle << " ("
                 << searchCat->category << ")" << endl;
        }
        searchCat = searchCat->next;
    }

    if (!found)
    {
        cout << "No tasks found in this category." << endl;
    }
}

void TaskLinkedList::displayTasks()
{
    TaskNode *temp = head;
    if (head == nullptr)
    {
        cout << "No tasks available." << endl;
        return;
    }
    cout << "\n----- Tasks (by priority) -----\n"
         << endl;

    while (temp != nullptr)
    {
        cout << "[" << temp->priority << "] "
             << temp->taskTitle << " ("
             << temp->category << ")" << endl;
        temp = temp->next;
    }
}

TaskLinkedList::~TaskLinkedList()
{
    while (head != nullptr)
    {
        TaskNode *temp = head;
        head = head->next;
        delete temp;
    }
}

vector<const TaskNode *> TaskLinkedList::searchTasksByTitle(string query)
{
    vector<const TaskNode *> results;
    TaskNode *temp = head;

    query = toLowerCase(query);

    while (temp != nullptr)
    {
        string title = toLowerCase(temp->taskTitle);

        if (title.find(query) != string::npos)
        {
            results.push_back(temp);
        }

        temp = temp->next;
    }

    return results;
}

vector<string> TaskLinkedList::getCategories()
{
    vector<string> categories;
    TaskNode *temp = head;

    while (temp != nullptr)
    {
        if (find(categories.begin(), categories.end(),
                 temp->category) == categories.end())
        {
            categories.push_back(temp->category);
        }

        temp = temp->next;
    }

    sort(categories.begin(), categories.end());

    return categories;
}
