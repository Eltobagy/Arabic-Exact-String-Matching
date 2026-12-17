
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

// Read file
string readFile(string filename)
{
    ifstream file(filename, ios::binary);
    string content, line;

    if (!file.is_open())
    {
        cout << "Cannot open: " << filename << endl;
        return "";
    }

    while (getline(file, line))
        content += line + "\n";

    return content;
}

// Naive Search
int naiveSearch(string text, string pattern, int &comparisons)
{
    int n = text.size(), m = pattern.size();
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

// KMP Search
int kmpSearch(string text, string pattern, int &comparisons)
{
    int n = text.size(), m = pattern.size();
    comparisons = 0;

    if (m == 0)
        return 0;

    vector<int> lps(m, 0);
    int len = 0;

    for (int i = 1; i < m;)
    {
        if (pattern[i] == pattern[len])
            lps[i++] = ++len;
        else if (len != 0)
            len = lps[len - 1];
        else
            lps[i++] = 0;
    }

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

        if (i < n && text[i] != pattern[j])
        {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    return -1;
}

// BMH Search
int bmhSearch(string text, string pattern, int &comparisons)
{
    int n = text.size(), m = pattern.size();
    comparisons = 0;

    if (m == 0)
        return 0;
    if (m > n)
        return -1;

    vector<int> shift(256, m);

    for (int i = 0; i < m - 1; i++)
        shift[(unsigned char)pattern[i]] = m - 1 - i;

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

// Run all algorithms
void testAlgorithms(string language, string text, string pattern)
{
    int comparisons;

    cout << "\n===== " << language << " =====\n";

    int result = naiveSearch(text, pattern, comparisons);
    cout << "Naive: " << result
         << " | Comparisons: " << comparisons << endl;

    result = kmpSearch(text, pattern, comparisons);
    cout << "KMP:   " << result
         << " | Comparisons: " << comparisons << endl;

    result = bmhSearch(text, pattern, comparisons);
    cout << "BMH:   " << result
         << " | Comparisons: " << comparisons << endl;
}

int main()
{
    string arabicText = readFile("data/arabic.txt");
    string englishText = readFile("data/english.txt");

    testAlgorithms("Arabic", arabicText, "الذكاء");
    testAlgorithms("English", englishText, "Machine");

    return 0;
}
