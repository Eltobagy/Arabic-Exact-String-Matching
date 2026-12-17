
#include <iostream>
#include <string>
#include <vector>
#include <cstdint>
#include <unordered_map>
#include <fstream>
#include <iterator>
#include <chrono>
using namespace std;

// Convert UTF-8 to Unicode code points
vector<uint32_t> utf8ToUnicode(string text)
{
    vector<uint32_t> result;

    for (int i = 0; i < text.size();)
    {
        unsigned char c = text[i];
        uint32_t cp = 0;
        int bytes = 0;

        if (c < 0x80)
        {
            cp = c;
            bytes = 1;
        }
        else if ((c & 0xE0) == 0xC0)
        {
            cp = c & 0x1F;
            bytes = 2;
        }
        else if ((c & 0xF0) == 0xE0)
        {
            cp = c & 0x0F;
            bytes = 3;
        }
        else if ((c & 0xF8) == 0xF0)
        {
            cp = c & 0x07;
            bytes = 4;
        }
        else
        {
            i++;
            continue;
        }

        for (int j = 1; j < bytes && i + j < text.size(); j++)
        {
            cp = (cp << 6) |
                 (static_cast<unsigned char>(text[i + j]) & 0x3F);
        }

        result.push_back(cp);
        i += bytes;
    }

    return result;
}

// Naive Search using Unicode code points
int naiveUnicodeSearch(
    vector<uint32_t> text,
    vector<uint32_t> pattern,
    int &comparisons)
{
    int n = text.size();
    int m = pattern.size();

    comparisons = 0;

    if (m == 0)
        return 0;
    if (m > n)
        return -1;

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

// KMP Search using Unicode code points
int kmpUnicodeSearch(
    vector<uint32_t> text,
    vector<uint32_t> pattern,
    int &comparisons)
{
    int n = text.size();
    int m = pattern.size();

    comparisons = 0;

    if (m == 0)
        return 0;
    if (m > n)
        return -1;

    vector<int> lps(m, 0);

    int len = 0;
    int k = 1;

    while (k < m)
    {
        if (pattern[k] == pattern[len])
        {
            len++;
            lps[k] = len;
            k++;
        }
        else if (len != 0)
        {
            len = lps[len - 1];
        }
        else
        {
            lps[k] = 0;
            k++;
        }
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

int bmhUnicodeSearch(
    vector<uint32_t> text,
    vector<uint32_t> pattern,
    int &comparisons)
{
    int n = text.size();
    int m = pattern.size();

    comparisons = 0;

    if (m == 0)
        return 0;
    if (m > n)
        return -1;

    unordered_map<uint32_t, int> shift;

    for (int i = 0; i < m - 1; i++)
    {
        shift[pattern[i]] = m - 1 - i;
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

        uint32_t lastChar = text[i + m - 1];

        if (shift.find(lastChar) != shift.end())
            i += shift[lastChar];
        else
            i += m;
    }

    return -1;
}

template <typename Function>
double measureTime(Function searchFunction, int repetitions)
{
    auto start = chrono::high_resolution_clock::now();

    int comparisons;
    volatile int result = -1;

    for (int i = 0; i < repetitions; i++)
    {
        result = searchFunction(comparisons);
    }

    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> duration = end - start;

    return duration.count() / repetitions;
}

int main()
{
    // Read Arabic file
    ifstream arabicFile("data/arabic.txt", ios::binary);

    string arabicText(
        (istreambuf_iterator<char>(arabicFile)),
        istreambuf_iterator<char>());

    arabicFile.close();

    // Read English file
    ifstream englishFile("data/english.txt", ios::binary);

    string englishText(
        (istreambuf_iterator<char>(englishFile)),
        istreambuf_iterator<char>());

    englishFile.close();

    // Convert texts to Unicode
    vector<uint32_t> arabic = utf8ToUnicode(arabicText);
    vector<uint32_t> english = utf8ToUnicode(englishText);

    vector<uint32_t> arabicPattern = utf8ToUnicode("كلمةغيرموجودة");
    vector<uint32_t> englishPattern = utf8ToUnicode("NotFound");

    int comparisons;

    cout << "===== Arabic Unicode =====" << endl;

    cout << "Naive: "
         << naiveUnicodeSearch(arabic, arabicPattern, comparisons)
         << " | Comparisons: " << comparisons << endl;

    cout << "KMP: "
         << kmpUnicodeSearch(arabic, arabicPattern, comparisons)
         << " | Comparisons: " << comparisons << endl;

    cout << "BMH: "
         << bmhUnicodeSearch(arabic, arabicPattern, comparisons)
         << " | Comparisons: " << comparisons << endl;

    cout << "\n===== English Unicode =====" << endl;

    cout << "Naive: "
         << naiveUnicodeSearch(english, englishPattern, comparisons)
         << " | Comparisons: " << comparisons << endl;

    cout << "KMP: "
         << kmpUnicodeSearch(english, englishPattern, comparisons)
         << " | Comparisons: " << comparisons << endl;

    cout << "BMH: "
         << bmhUnicodeSearch(english, englishPattern, comparisons)
         << " | Comparisons: " << comparisons << endl;

    return 0;
}
