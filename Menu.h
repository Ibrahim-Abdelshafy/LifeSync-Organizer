#pragma once
#include <string>
#include "TaskLinkedList.h"
#include "EventHeap.h"
#include "NoteManager.h"

class Menu
{
private:
    TaskLinkedList tasks;
    EventHeap events;
    NoteManager notes;

    void taskMenu();
    void eventMenu();
    void noteMenu();
    bool readInteger(int &value);
    bool isBlank(std::string text);
    bool readText(std::string &value, std::string prompt, bool allowBlank = false);
    bool isValidDateTime(std::string time);

public:
    void mainMenu();
};