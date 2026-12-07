#pragma once

// Простое множество целых чисел на основе хеш-таблицы с цепочками.
// В среднем добавление, удаление и поиск выполняются за O(1).
class IntSet
{
private:
    struct Node
    {
        int value;
        Node *next;
    };

    static const int TABLE_SIZE = 1009;
    Node *buckets[TABLE_SIZE];

    int getIndex(int value) const
    {
        int index = value % TABLE_SIZE;
        if (index < 0)
            index = -index;
        return index;
    }

public:
    IntSet()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
            buckets[i] = nullptr;
    }

    ~IntSet()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            Node *current = buckets[i];
            while (current != nullptr)
            {
                Node *next = current->next;
                delete current;
                current = next;
            }
        }
    }

    IntSet(const IntSet &) = delete;
    IntSet &operator=(const IntSet &) = delete;

    bool add(int value)
    {
        int index = getIndex(value);
        Node *current = buckets[index];

        while (current != nullptr)
        {
            if (current->value == value)
                return false;
            current = current->next;
        }

        Node *newNode = new Node;
        newNode->value = value;
        newNode->next = buckets[index];
        buckets[index] = newNode;
        return true;
    }

    bool remove(int value)
    {
        int index = getIndex(value);
        Node *current = buckets[index];
        Node *previous = nullptr;

        while (current != nullptr)
        {
            if (current->value == value)
            {
                if (previous == nullptr)
                    buckets[index] = current->next;
                else
                    previous->next = current->next;

                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }

        return false;
    }

    bool contains(int value) const
    {
        int index = getIndex(value);
        Node *current = buckets[index];

        while (current != nullptr)
        {
            if (current->value == value)
                return true;
            current = current->next;
        }

        return false;
    }
};
