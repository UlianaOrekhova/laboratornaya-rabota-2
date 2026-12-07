#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Set.h"

using namespace std;

void executeQuery(const string &query, IntSet &items)
{
    stringstream input(query);
    string operation;
    int value;

    if (!(input >> operation))
        return;

    if (operation == "SETADD")
    {
        if (!(input >> value))
        {
            cout << "Invalid arguments" << endl;
            return;
        }

        if (items.add(value))
            cout << "OK" << endl;
        else
            cout << "EXISTS" << endl;
    }
    else if (operation == "SETDEL")
    {
        if (!(input >> value))
        {
            cout << "Invalid arguments" << endl;
            return;
        }

        if (items.remove(value))
            cout << "OK" << endl;
        else
            cout << "NOT FOUND" << endl;
    }
    else if (operation == "SET_AT")
    {
        if (!(input >> value))
        {
            cout << "Invalid arguments" << endl;
            return;
        }

        if (items.contains(value))
            cout << "TRUE" << endl;
        else
            cout << "FALSE" << endl;
    }
    else
    {
        cout << "Unknown command" << endl;
    }
}

int main(int argc, char *argv[])
{
    IntSet items;
    string fileName;
    string query;

    for (int i = 1; i < argc; i++)
    {
        string argument = argv[i];

        if (argument == "--file" && i + 1 < argc)
        {
            fileName = argv[i + 1];
            i++;
        }
        else if (argument == "--query" && i + 1 < argc)
        {
            query = argv[i + 1];
            i++;
        }
    }

    if (!fileName.empty())
    {
        ifstream file(fileName);
        if (!file.is_open())
        {
            cout << "Cannot open file" << endl;
            return 1;
        }

        int value;
        while (file >> value)
            items.add(value);
    }

    if (!query.empty())
    {
        executeQuery(query, items);
        return 0;
    }

    string line;
    while (getline(cin, line))
    {
        if (line == "EXIT")
            break;
        executeQuery(line, items);
    }

    return 0;
}
