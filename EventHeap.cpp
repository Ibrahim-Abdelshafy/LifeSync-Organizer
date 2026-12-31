#include "EventHeap.h"

void EventHeap::heapifyUp(int index)
{
    while (index != 0)
    {
        int parent = (index - 1) / 2;
        if (heap[index].eventTime < heap[parent].eventTime)
        {
            swap(heap[index], heap[parent]);
            index = parent;
        }
        else
        {
            break;
        }
    }
}

void EventHeap::heapifyDown(int index)
{

    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;
        if (left < heap.size() && heap[index].eventTime > heap[left].eventTime)
        {
            smallest = left;
        }
        if (right < heap.size() && heap[smallest].eventTime > heap[right].eventTime)
        {
            smallest = right;
        }
        if (smallest != index)
        {
            swap(heap[smallest], heap[index]);
            index = smallest;
        }
        else
            break;
    }
}

void EventHeap::addEvent(string title, string time, string desc)
{
    Event newEvent(title, time, desc);
    heap.push_back(newEvent);
    heapifyUp(heap.size() - 1);
}

bool EventHeap::removeEvent()
{
    if (heap.empty())
    {
        return false;
    }
    heap[0] = heap[heap.size() - 1];
    heap.pop_back();
    if (heap.empty())
    {
        return true;
    }
    heapifyDown(0);
    return true;
}

const Event *EventHeap::getNextEvent()
{
    if (heap.empty())
    {
        return nullptr;
    }
    return &heap[0];
}

void EventHeap::displayAllEvents()
{
    if (heap.empty())
    {
        cout << "No events scheduled." << endl;
        return;
    }
    cout << "\n----- Events (chronological order) -----\n";
    EventHeap temp = *this;
    while (!temp.heap.empty())
    {
        const Event *current = temp.getNextEvent();
        cout << "Title: " << current->eventTitle << endl;
        cout << "Time: " << current->eventTime << endl;
        cout << "Description: " << current->description << endl;
        cout << "---------------------------------------" << endl;
        temp.removeEvent();
    }
}
