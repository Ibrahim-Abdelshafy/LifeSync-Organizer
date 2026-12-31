#include "Stack.h"

void Stack::push(string content)
{
    stack.push_back(content);
}

string Stack::pop()
{
    if (stack.empty())
    {
        return "";
    }
    string val = stack.back();
    stack.pop_back();

    return val;
}

string Stack::top()
{
    if (stack.empty())
    {
        return "";
    }

    return stack.back();
}

bool Stack::isEmpty()
{
    return stack.empty();
}
    
