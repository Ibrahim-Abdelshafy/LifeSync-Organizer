#pragma once
#include <string>
#include "Stack.h"

using namespace std;

class Note
{
public:
    string title;
    string content;
    Stack history;
    Note(string t, string con)
    {
        title = t;
        content = con;
    }
};