#include <iostream>
#include <string>
#include <unordered_map>
#include "structures/DoublyList.h"

using namespace std;

class LRUCache
{
private:
    int capacity;
    DSpisok recentKeys;
    unordered_map<int, int> values;
    unordered_map<int, DNode *> positions;

public:
    LRUCache(int cacheCapacity)
    {
        capacity = cacheCapacity;
    }

    void set(int key, int value)
    {
        if (capacity <= 0)
            return;

        unordered_map<int, int>::iterator found = values.find(key);

        if (found != values.end())
        {
            found->second = value;
            recentKeys.moveToFront(positions[key]);
            return;
        }

        if ((int)values.size() >= capacity)
        {
            DNode *oldNode = recentKeys.Tail();
            if (oldNode != nullptr)
            {
                int oldKey = stoi(oldNode->info);
                recentKeys.eraseNode(oldNode);
                values.erase(oldKey);
                positions.erase(oldKey);
            }
        }

        DNode *newNode = recentKeys.pushFrontNode(to_string(key));
        values[key] = value;
        positions[key] = newNode;
    }

    int get(int key)
    {
        unordered_map<int, int>::iterator found = values.find(key);
        if (found == values.end())
            return -1;

        recentKeys.moveToFront(positions[key]);
        return found->second;
    }
};

int main()
{
    int capacity;
    int q;

    cin >> capacity >> q;

    LRUCache cache(capacity);
    bool firstAnswer = true;

    for (int i = 0; i < q; i++)
    {
        string operation;
        cin >> operation;

        if (operation == "SET")
        {
            int key;
            int value;
            cin >> key >> value;
            cache.set(key, value);
        }
        else if (operation == "GET")
        {
            int key;
            cin >> key;
            int answer = cache.get(key);

            if (!firstAnswer)
                cout << " ";
            cout << answer << endl;
            firstAnswer = false;
        }
    }

    if (!firstAnswer)
        cout << endl;

    return 0;
}
