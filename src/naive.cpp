
#include <iostream>
#include <string>
using namespace std;

int naiveSearch(string text, string pattern, int &comparisons)
{
    int n = text.size();
    int m = pattern.size();

    comparisons = 0;

    for (int i = 0; i <= n - m; i++)
    {
        int j = 0;

        while (j < m)
        {
            comparisons++;

            if (text[i + j] != pattern[j])
                break;

            j++;
        }

        if (j == m)
            return i;
    }

    return -1;
}
