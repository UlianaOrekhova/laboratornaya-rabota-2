#include <iostream>
#include <string>
#include <cctype>
#include "structures/Stack.h"

using namespace std;

bool isValidXML(const string &text)
{
    StackData tags;
    int i = 0;

    while (i < (int)text.length())
    {
        if (text[i] != '<')
            return false;
        i++;

        bool closing = false;
        if (i < (int)text.length() && text[i] == '/')
        {
            closing = true;
            i++;
        }

        int start = i;
        while (i < (int)text.length() && text[i] >= 'a' && text[i] <= 'z')
            i++;

        if (start == i)
            return false;

        string name = text.substr(start, i - start);

        if (i >= (int)text.length() || text[i] != '>')
            return false;
        i++;

        if (closing)
        {
            string lastTag;
            if (!tags.pop(lastTag))
                return false;
            if (lastTag != name)
                return false;
        }
        else
        {
            tags.push(name);
        }
    }

    return tags.empty();
}

int main()
{
	cout << "Введите XML-строку:\n";
	
    string text;
    getline(cin, text);

    if (text.empty())
        getline(cin, text);

    string cleanText;
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (!isspace((unsigned char)text[i]))
            cleanText += text[i];
    }
    text = cleanText;

    if (isValidXML(text))
    {
        cout << text << endl;
        return 0;
    }

    string symbols = "abcdefghijklmnopqrstuvwxyz<>/";
    bool found = false;
    string answer;

    for (int i = (int)text.length() - 1; i >= 0 && !found; i--)
    {
        char oldSymbol = text[i];

        for (int j = 0; j < (int)symbols.length(); j++)
        {
            if (symbols[j] == oldSymbol)
                continue;

            text[i] = symbols[j];
            if (isValidXML(text))
            {
                answer = text;
                found = true;
                break;
            }
        }

        text[i] = oldSymbol;
    }

    if (found)
        cout << answer << endl;
    else
        cout << "Incorrect" << endl;

    return 0;
}
