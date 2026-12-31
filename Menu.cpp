#include "Menu.h"
#include <iostream>
#include <sstream>
#include <cctype>

using namespace std;

// ========================================
//           VALIDATION FUNCTIONS
// ========================================

bool Menu::readInteger(int &value)
{
    string input;
    char extra;
    int number;

    if (!getline(cin, input))
    {
        return false;
    }

    stringstream ss(input);
    ss >> number;

    if (ss.fail())
    {
        return false;
    }

    if (ss >> extra)
    {
        return false;
    }

    value = number;
    return true;
}

bool Menu::isBlank(string text)
{
    for (unsigned char c : text)
    {
        if (!isspace(c))
        {
            return false;
        }
    }

    return true;
}

bool Menu::readText(string &value, string prompt, bool allowBlank)
{
    while (true)
    {
        cout << prompt;

        if (!getline(cin, value))
        {
            return false;
        }

        if (!allowBlank && isBlank(value))
        {
            cout << "Input cannot be empty!" << endl;
        }
        else
        {
            return true;
        }
    }
}

bool Menu::isValidDateTime(string time)
{
    // Check the required length
    if (time.length() != 16)
    {
        return false;
    }

    // Check the required separators
    if (time[4] != '-' || time[7] != '-' ||
        time[10] != ' ' || time[13] != ':')
    {
        return false;
    }

    // Check that all other characters are digits
    for (int i = 0; i < 16; i++)
    {
        if (i == 4 || i == 7 || i == 10 || i == 13)
        {
            continue;
        }

        if (time[i] < '0' || time[i] > '9')
        {
            return false;
        }
    }

    // Extract individual date and time components
    int year = stoi(time.substr(0, 4));
    int month = stoi(time.substr(5, 2));
    int day = stoi(time.substr(8, 2));
    int hour = stoi(time.substr(11, 2));
    int minute = stoi(time.substr(14, 2));

    // Validate year and month
    if (year < 1 || month < 1 || month > 12)
    {
        return false;
    }

    // Validate hours and minutes
    if (hour < 0 || hour > 23 ||
        minute < 0 || minute > 59)
    {
        return false;
    }

    // Number of days in each month
    int daysInMonth[12] =
        {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31};

    // Check for leap years
    if ((year % 4 == 0 && year % 100 != 0) ||
        year % 400 == 0)
    {
        daysInMonth[1] = 29;
    }

    // Validate day
    if (day < 1 || day > daysInMonth[month - 1])
    {
        return false;
    }

    return true;
}

// ========================================
//                TASK MENU
// ========================================

void Menu::taskMenu()
{
    int choice;

    while (true)
    {
        cout << "\n========== TASK MANAGEMENT ==========\n\n";
        cout << "1. Add Task\n";
        cout << "2. Remove Task\n";
        cout << "3. Search Task by Title\n";
        cout << "4. Search Tasks by Category\n";
        cout << "5. Display All Tasks\n";
        cout << "6. Return to Main Menu\n";
        cout << "\nEnter your choice: ";

        if (!readInteger(choice))
        {
            if (cin.eof() || cin.fail())
            {
                return;
            }

            cout << "Invalid input. Please enter a whole number." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            string title, category;
            int priority;

            if (!readText(title, "Please enter task title: "))
            {
                return;
            }

            if (!readText(category, "Please enter task category: "))
            {
                return;
            }

            cout << "Please enter task priority: ";

            if (!readInteger(priority))
            {
                if (cin.eof() || cin.fail())
                {
                    return;
                }

                cout << "Invalid priority. Please enter a whole number." << endl;
                break;
            }

            if (priority <= 0)
            {
                cout << "Priority must be a positive integer!" << endl;
                break;
            }

            tasks.addTask(title, category, priority);
            cout << "Task added successfully!" << endl;

            break;
        }

        case 2:
        {
            string title;

            if (!readText(title, "Please enter task title: "))
            {
                return;
            }

            if (tasks.removeTask(title))
            {
                cout << "Task removed successfully!" << endl;
            }
            else
            {
                cout << "Task not found!" << endl;
            }

            break;
        }

        case 3:
        {
            string query;

            if (!readText(query, "Please enter task title or keyword: "))
            {
                return;
            }

            vector<const TaskNode *> results =
                tasks.searchTasksByTitle(query);

            if (results.empty())
            {
                cout << "No matching tasks found!" << endl;
            }
            else
            {
                cout << "\n----- Search Results -----\n\n";

                for (const TaskNode *task : results)
                {
                    cout << "[" << task->priority << "] "
                         << task->taskTitle << " ("
                         << task->category << ")" << endl;
                }

                cout << "\n"
                     << results.size()
                     << " matching task(s) found." << endl;
            }

            break;
        }

        case 4:
        {
            vector<string> categories = tasks.getCategories();

            if (categories.empty())
            {
                cout << "No categories available!" << endl;
                break;
            }

            cout << "\n----- Available Categories -----\n\n";

            for (size_t i = 0; i < categories.size(); i++)
            {
                cout << i + 1 << ". " << categories[i] << endl;
            }

            cout << "0. Cancel\n";
            cout << "\nSelect a category: ";

            int selection;

            if (!readInteger(selection))
            {
                if (cin.eof() || cin.fail())
                {
                    return;
                }

                cout << "Invalid input. Please enter a whole number."
                     << endl;
                break;
            }

            if (selection == 0)
            {
                break;
            }

            if (selection < 1 ||
                static_cast<size_t>(selection) > categories.size())
            {
                cout << "Invalid category selection!" << endl;
                break;
            }

            tasks.searchTaskByCategory(categories[selection - 1]);

            break;
        }

        case 5:
            tasks.displayTasks();
            break;

        case 6:
            return;

        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
    }
}

// ========================================
//               EVENT MENU
// ========================================

void Menu::eventMenu()
{
    int choice;

    while (true)
    {
        cout << "\n========== EVENT SCHEDULER ==========\n\n";
        cout << "1. Add Event\n";
        cout << "2. Remove Earliest Event\n";
        cout << "3. View Next Event\n";
        cout << "4. Display All Events\n";
        cout << "5. Return to Main Menu\n";
        cout << "\nEnter your choice: ";

        if (!readInteger(choice))
        {
            if (cin.eof() || cin.fail())
            {
                return;
            }

            cout << "Invalid input. Please enter a whole number." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            string title, time, desc;

            if (!readText(title, "Please enter event title: "))
            {
                return;
            }

            if (!readText(time,
                          "Please enter event date and time (YYYY-MM-DD HH:MM): "))
            {
                return;
            }

            if (!isValidDateTime(time))
            {
                cout << "Invalid date or time!" << endl;
                break;
            }

            if (!readText(desc, "Please enter event description: ", true))
            {
                return;
            }

            events.addEvent(title, time, desc);
            cout << "Event added successfully!" << endl;

            break;
        }

        case 2:
        {
            if (events.removeEvent())
            {
                cout << "Event removed successfully!" << endl;
            }
            else
            {
                cout << "No events available to remove!" << endl;
            }

            break;
        }

        case 3:
        {
            const Event *e = events.getNextEvent();

            if (e == nullptr)
            {
                cout << "No upcoming event!" << endl;
            }
            else
            {
                cout << "\n----- Next Scheduled Event -----\n\n";
                cout << "Title: " << e->eventTitle << endl;
                cout << "Time: " << e->eventTime << endl;
                cout << "Description: " << e->description << endl;
            }

            break;
        }

        case 4:
            events.displayAllEvents();
            break;

        case 5:
            return;

        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
    }
}

// ========================================
//               NOTES MENU
// ========================================

void Menu::noteMenu()
{
    int choice;

    while (true)
    {
        cout << "\n========== NOTES MANAGER ==========\n\n";
        cout << "1. Add Note\n";
        cout << "2. Update Note\n";
        cout << "3. Undo Note Update\n";
        cout << "4. Display All Notes\n";
        cout << "5. Return to Main Menu\n";
        cout << "\nEnter your choice: ";

        if (!readInteger(choice))
        {
            if (cin.eof() || cin.fail())
            {
                return;
            }

            cout << "Invalid input. Please enter a whole number." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
        {
            string title, content;

            if (!readText(title, "Please enter note title: "))
            {
                return;
            }

            if (!readText(content, "Please enter note content: ", true))
            {
                return;
            }

            if (notes.addNote(title, content))
            {
                cout << "Note created successfully!" << endl;
            }
            else
            {
                cout << "A note with this title already exists!" << endl;
            }

            break;
        }

        case 2:
        {
            string title, newContent;

            if (!readText(title, "Please enter note title: "))
            {
                return;
            }

            if (!readText(newContent, "Please enter new note content: ", true))
            {
                return;
            }

            if (notes.updateNote(title, newContent))
            {
                cout << "Note updated successfully!" << endl;
            }
            else
            {
                cout << "Note not found!" << endl;
            }

            break;
        }

        case 3:
        {
            string title;

            if (!readText(title, "Please enter note title: "))
            {
                return;
            }

            if (notes.undoNoteUpdate(title))
            {
                cout << "Note update successfully undone!" << endl;
            }
            else
            {
                cout << "Note not found or no previous versions available!"
                     << endl;
            }

            break;
        }

        case 4:
            notes.displayNotes();
            break;

        case 5:
            return;

        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
    }
}

// ========================================
//                MAIN MENU
// ========================================

void Menu::mainMenu()
{
    int choice;

    while (true)
    {
        cout << "\n========================================\n";
        cout << "           LIFESYNC ORGANIZER\n";
        cout << "========================================\n\n";
        cout << "1. Task Management\n";
        cout << "2. Event Scheduling\n";
        cout << "3. Note-Taking\n";
        cout << "4. Exit\n";
        cout << "\nEnter your choice: ";

        if (!readInteger(choice))
        {
            if (cin.eof() || cin.fail())
            {
                return;
            }

            cout << "Invalid input. Please enter a whole number." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
            taskMenu();
            break;

        case 2:
            eventMenu();
            break;

        case 3:
            noteMenu();
            break;

        case 4:
            cout << "\nThank you for using LifeSync Organizer!\n";
            return;

        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
    }
}