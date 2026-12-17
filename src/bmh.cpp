
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int bmhSearch(string text, string pattern, int &comparisons)
{
    int n = text.size();
    int m = pattern.size();

    comparisons = 0;

    if (m == 0)
        return 0;
    if (m > n)
        return -1;

    vector<int> shift(256, m);

    for (int i = 0; i < m - 1; i++)
    {
        shift[(unsigned char)pattern[i]] = m - 1 - i;
    }

    int i = 0;

    while (i <= n - m)
    {
        int j = m - 1;

        while (j >= 0)
        {
            comparisons++;

            if (pattern[j] != text[i + j])
                break;

            j--;
        }

        if (j < 0)
            return i;

        i += shift[(unsigned char)text[i + m - 1]];
    }

    return -1;
}
