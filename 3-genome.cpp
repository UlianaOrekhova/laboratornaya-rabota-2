#include <iostream>
#include <string>
#include "Set.h"

using namespace std;

int main()
{
    string firstGenome;
    string secondGenome;

    cin >> firstGenome;
    cin >> secondGenome;

    IntSet pairs;

    // Запоминаем все пары соседних букв второго генома.
    for (int i = 0; i + 1 < (int)secondGenome.length(); i++)
    {
        int firstLetter = secondGenome[i] - 'A';
        int secondLetter = secondGenome[i + 1] - 'A';
        int code = firstLetter * 26 + secondLetter;
        pairs.add(code);
    }

    int answer = 0;

    // Считаем каждое вхождение пары в первом геноме.
    for (int i = 0; i + 1 < (int)firstGenome.length(); i++)
    {
        int firstLetter = firstGenome[i] - 'A';
        int secondLetter = firstGenome[i + 1] - 'A';
        int code = firstLetter * 26 + secondLetter;

        if (pairs.contains(code))
            answer++;
    }

    cout << answer << endl;
    return 0;
}
