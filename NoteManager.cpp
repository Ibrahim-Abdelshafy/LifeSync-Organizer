#include "NoteManager.h"
#include <iostream>

bool NoteManager::addNote(string title, string content)
{
    if (notes.find(title) != notes.end())
    {
        return false;
    }

    Note n(title, content);
    notes.emplace(n.title, n);
    return true;
}

bool NoteManager::updateNote(string title, string newContent)
{
    if (notes.find(title) == notes.end())
    {
        return false;
    }

    Note &n = notes.at(title);
    n.history.push(n.content);
    n.content = newContent;
    return true;
}

bool NoteManager::undoNoteUpdate(string title)
{
    if (notes.find(title) == notes.end())
    {
        return false;
    }

    Note &n = notes.at(title);
    if (n.history.isEmpty())
    {
        return false;
    }

    n.content = n.history.pop();
    return true;
}

void NoteManager::displayNotes()
{

    if (notes.empty())
    {
        cout << "No notes available!" << endl;
        return;
    }

    cout << "\n----- Saved Notes -----\n"
         << endl;

    for (const auto &n : notes)
    {
        cout << "Title: " << n.second.title << endl;
        cout << "Content: " << n.second.content << endl;
        cout << "---------------------------------------" << endl;
    }
}
