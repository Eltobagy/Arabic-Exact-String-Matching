
#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> buildLPS(string pattern)
{
    int m = pattern.size();
    vector<int> lps(m, 0);

    int len = 0;
    int i = 1;

    while (i < m)
    {
        if (pattern[i] == pattern[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else
        {
            if (len != 0)
                len = lps[len - 1];
            else
            {
                lps[i] = 0;
                i++;
            }
        }
    }

    return lps;
}

int kmpSearch(string text, string pattern, int &comparisons)
{
    int n = text.size();
    int m = pattern.size();

    comparisons = 0;

    if (m == 0)
        return 0;

    vector<int> lps = buildLPS(pattern);

    int i = 0, j = 0;

    while (i < n)
    {
        comparisons++;

        if (text[i] == pattern[j])
        {
            i++;
            j++;
        }

        if (j == m)
            return i - j;

        else if (i < n && text[i] != pattern[j])
        {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    return -1;
}
