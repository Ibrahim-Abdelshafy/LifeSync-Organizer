#pragma once
#include <iostream>

using namespace std;

class Event
{
public:
    string eventTitle;
    string eventTime;
    string description;
    Event(string title, string time, string desc)
    {
        eventTitle = title;
        eventTime = time;
        description = desc;
    }
};
