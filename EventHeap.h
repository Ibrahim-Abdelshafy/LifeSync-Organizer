#pragma once
#include "Event.h"
#include <vector>

class EventHeap
{
private:
    vector<Event> heap;
    void heapifyUp(int index);
    void heapifyDown(int index);
public:
    void addEvent(string title,string time,string desc);
    bool removeEvent();
    const Event* getNextEvent();
    void displayAllEvents();
    
};



