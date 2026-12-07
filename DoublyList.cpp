#include "DoublyList.h"

DSpisok::DSpisok()
{
    head = nullptr;
    tail = nullptr;
    count = 0;
}

DSpisok::~DSpisok()
{
    DNode *current = head;
    while (current != nullptr)
    {
        DNode *next = current->next;
        delete current;
        current = next;
    }
}

DNode *DSpisok::findNode(const std::string &value) const
{
    DNode *current = head;
    while (current != nullptr)
    {
        if (current->info == value)
            return current;
        current = current->next;
    }
    return nullptr;
}

DNode *DSpisok::pushFrontNode(const std::string &value)
{
    DNode *newNode = new DNode{value, head, nullptr};
    if (head != nullptr)
        head->prev = newNode;
    else
        tail = newNode;
    head = newNode;
    count++;
    return newNode;
}

void DSpisok::pushFront(const std::string &value)
{
    pushFrontNode(value);
}

void DSpisok::moveToFront(DNode *node)
{
    if (node == nullptr || node == head)
        return;

    if (node->prev != nullptr)
        node->prev->next = node->next;
    if (node->next != nullptr)
        node->next->prev = node->prev;
    else
        tail = node->prev;

    node->prev = nullptr;
    node->next = head;
    head->prev = node;
    head = node;
}

void DSpisok::eraseNode(DNode *node)
{
    if (node == nullptr)
        return;

    if (node->prev != nullptr)
        node->prev->next = node->next;
    else
        head = node->next;

    if (node->next != nullptr)
        node->next->prev = node->prev;
    else
        tail = node->prev;

    delete node;
    count--;
}

DNode *DSpisok::Tail() const
{
    return tail;
}

void DSpisok::pushBack(const std::string &value)
{
    DNode *newNode = new DNode{value, nullptr, tail};
    if (tail != nullptr)
        tail->next = newNode;
    else
        head = newNode;
    tail = newNode;
    count++;
}

bool DSpisok::insertBefore(const std::string &target, const std::string &value)
{
    DNode *current = findNode(target);
    if (current == nullptr)
        return false;
    if (current == head)
    {
        pushFront(value);
        return true;
    }
    DNode *newNode = new DNode{value, current, current->prev};
    current->prev->next = newNode;
    current->prev = newNode;
    count++;
    return true;
}

bool DSpisok::insertAfter(const std::string &target, const std::string &value)
{
    DNode *current = findNode(target);
    if (current == nullptr)
        return false;
    if (current == tail)
    {
        pushBack(value);
        return true;
    }
    DNode *newNode = new DNode{value, current->next, current};
    current->next->prev = newNode;
    current->next = newNode;
    count++;
    return true;
}

bool DSpisok::eraseValue(const std::string &value)
{
    DNode *current = findNode(value);
    if (current == nullptr)
        return false;
    eraseNode(current);
    return true;
}

bool DSpisok::eraseAt(int index, std::string &value)
{
    if (index < 0 || index >= count)
        return false;

    DNode *current;
    if (index < count / 2)
    {
        current = head;
        for (int i = 0; i < index; i++)
            current = current->next;
    }
    else
    {
        current = tail;
        for (int i = count - 1; i > index; i--)
            current = current->prev;
    }

    value = current->info;
    eraseNode(current);
    return true;
}

bool DSpisok::eraseHead(std::string &value)
{
    return eraseAt(0, value);
}

bool DSpisok::eraseTail(std::string &value)
{
    return eraseAt(count - 1, value);
}

bool DSpisok::eraseBefore(const std::string &target, std::string &value)
{
    DNode *current = findNode(target);
    if (current == nullptr || current->prev == nullptr)
        return false;
    DNode *removed = current->prev;
    value = removed->info;
    eraseNode(removed);
    return true;
}

bool DSpisok::eraseAfter(const std::string &target, std::string &value)
{
    DNode *current = findNode(target);
    if (current == nullptr || current->next == nullptr)
        return false;
    DNode *removed = current->next;
    value = removed->info;
    eraseNode(removed);
    return true;
}

bool DSpisok::getAt(int index, std::string &value) const
{
    if (index < 0 || index >= count)
        return false;

    DNode *current;
    if (index < count / 2)
    {
        current = head;
        for (int i = 0; i < index; i++)
            current = current->next;
    }
    else
    {
        current = tail;
        for (int i = count - 1; i > index; i--)
            current = current->prev;
    }

    value = current->info;
    return true;
}

bool DSpisok::contains(const std::string &value) const
{
    return findNode(value) != nullptr;
}

int DSpisok::length() const
{
    return count;
}

bool DSpisok::empty() const
{
    return count == 0;
}

void DSpisok::writeValues(std::ostream &out) const
{
    DNode *current = head;
    while (current != nullptr)
    {
        out << " " << current->info;
        current = current->next;
    }
}
