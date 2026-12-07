#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <cctype>
#include <limits>
#include "structures/Array.h"

using namespace std;

string toLowerWord(const string &word)
{
    string result = word;
    for (int i = 0; i < (int)result.length(); i++)
        result[i] = (char)tolower((unsigned char)result[i]);
    return result;
}

int countUpperLetters(const string &word)
{
    int count = 0;
    for (int i = 0; i < (int)word.length(); i++)
    {
        if (isupper((unsigned char)word[i]))
            count++;
    }
    return count;
}

int main()
{
    int n;
    cin >> n;

    map<string, vector<string> > dictionary;

    for (int i = 0; i < n; i++)
    {
        string word;
        cin >> word;
        dictionary[toLowerWord(word)].push_back(word);
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string textLine;
    getline(cin, textLine);

    ArrayData words;
    stringstream textInput(textLine);
    string word;

    while (textInput >> word)
        words.pushBack(word);

    int errors = 0;

    for (int i = 0; i < words.length(); i++)
    {
        string currentWord;
        words.getAt(i, currentWord);

        string key = toLowerWord(currentWord);
        map<string, vector<string> >::iterator found = dictionary.find(key);

        if (found != dictionary.end())
        {
            bool correct = false;

            for (int j = 0; j < (int)found->second.size(); j++)
            {
                if (found->second[j] == currentWord)
                    correct = true;
            }

            if (!correct)
                errors++;
        }
        else
        {
            if (countUpperLetters(currentWord) != 1)
                errors++;
        }
    }

    cout << errors << endl;
    return 0;
}
