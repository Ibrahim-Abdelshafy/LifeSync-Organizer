#pragma once
#include "Note.h"
#include <unordered_map>

class NoteManager
{
private:
    unordered_map<string, Note> notes;

public:
    bool addNote(string title, string content);
    bool updateNote(string title, string newContent);
    bool undoNoteUpdate(string title);
    void displayNotes();
};