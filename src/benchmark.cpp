
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <cstdint>

using namespace std;
using namespace chrono;

using Text = vector<uint32_t>;

string readFile(const string &filename)
{
    ifstream file(filename, ios::binary);
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

Text toBytes(const string &s)
{
    Text result;

    for (unsigned char c : s)
        result.push_back(c);

    return result;
}

Text toUnicode(const string &s)
{
    Text result;

    for (size_t i = 0; i < s.size();)
    {
        unsigned char c = s[i];
        uint32_t code = 0;
        size_t len = 0;

        if (c < 0x80)
        {
            code = c;
            len = 1;
        }
        else if ((c & 0xE0) == 0xC0)
        {
            code = c & 0x1F;
            len = 2;
        }
        else if ((c & 0xF0) == 0xE0)
        {
            code = c & 0x0F;
            len = 3;
        }
        else if ((c & 0xF8) == 0xF0)
        {
            code = c & 0x07;
            len = 4;
        }
        else
        {
            i++;
            continue;
        }

        if (i + len > s.size())
            break;

        bool valid = true;

        for (size_t j = 1; j < len; j++)
        {
            unsigned char next = s[i + j];

            if ((next & 0xC0) != 0x80)
            {
                valid = false;
                break;
            }

            code = (code << 6) | (next & 0x3F);
        }

        if (valid)
        {
            result.push_back(code);
            i += len;
        }
        else
        {
            i++;
        }
    }

    return result;
}

int naiveSearch(
    const Text &text,
    const Text &pattern,
    long long &comparisons)
{
    comparisons = 0;

    if (pattern.empty())
        return 0;

    if (pattern.size() > text.size())
        return -1;

    for (size_t i = 0; i <= text.size() - pattern.size(); i++)
    {
        size_t j = 0;

        while (j < pattern.size())
        {
            comparisons++;

            if (text[i + j] != pattern[j])
                break;

            j++;
        }

        if (j == pattern.size())
            return (int)i;
    }

    return -1;
}

vector<int> buildLPS(const Text &pattern)
{
    vector<int> lps(pattern.size(), 0);

    int len = 0;
    size_t i = 1;

    while (i < pattern.size())
    {
        if (pattern[i] == pattern[len])
        {
            lps[i++] = ++len;
        }
        else if (len != 0)
        {
            len = lps[len - 1];
        }
        else
        {
            lps[i++] = 0;
        }
    }

    return lps;
}

int kmpSearch(
    const Text &text,
    const Text &pattern,
    long long &comparisons)
{
    comparisons = 0;

    if (pattern.empty())
        return 0;

    if (pattern.size() > text.size())
        return -1;

    vector<int> lps = buildLPS(pattern);

    size_t i = 0, j = 0;

    while (i < text.size())
    {
        comparisons++;

        if (text[i] == pattern[j])
        {
            i++;
            j++;

            if (j == pattern.size())
                return (int)(i - j);
        }
        else if (j != 0)
        {
            j = lps[j - 1];
        }
        else
        {
            i++;
        }
    }

    return -1;
}

int bmhSearch(
    const Text &text,
    const Text &pattern,
    long long &comparisons)
{
    comparisons = 0;

    if (pattern.empty())
        return 0;

    if (pattern.size() > text.size())
        return -1;

    unordered_map<uint32_t, size_t> shift;

    size_t m = pattern.size();

    for (size_t i = 0; i < m - 1; i++)
        shift[pattern[i]] = m - 1 - i;

    size_t pos = 0;

    while (pos <= text.size() - m)
    {
        int j = (int)m - 1;

        while (j >= 0)
        {
            comparisons++;

            if (pattern[j] != text[pos + j])
                break;

            j--;
        }

        if (j < 0)
            return (int)pos;

        auto it = shift.find(text[pos + m - 1]);

        size_t step = (it == shift.end()) ? m : it->second;

        pos += max((size_t)1, step);
    }

    return -1;
}

int librarySearch(
    const Text &text,
    const Text &pattern,
    long long &comparisons)
{
    comparisons = 0;

    auto found = search(
        text.begin(), text.end(),
        pattern.begin(), pattern.end());

    if (found == text.end())
        return -1;

    return (int)(found - text.begin());
}

template <typename Function>
double measureTime(Function function, int repetitions)
{
    volatile int result = -1;

    auto start = high_resolution_clock::now();

    for (int i = 0; i < repetitions; i++)
        result = function();

    auto finish = high_resolution_clock::now();

    duration<double, micro> elapsed = finish - start;

    return elapsed.count() / repetitions;
}

template <typename Function>
void benchmark(
    const string &name,
    Function function,
    const Text &text,
    const Text &pattern)
{
    const int repetitions = 10000;
    const int runs = 5;

    long long comparisons = 0;

    int position = function(comparisons);

    cout << "\n"
         << name << endl;
    cout << "Position: " << position << endl;
    cout << "Comparisons: " << comparisons << endl;

    function(comparisons); // Warm-up

    vector<double> times;

    for (int i = 0; i < runs; i++)
    {
        double elapsed = measureTime(
            [&]()
            {
                long long ignored = 0;
                return function(ignored);
            },
            repetitions);

        times.push_back(elapsed);
    }

    sort(times.begin(), times.end());

    cout << fixed << setprecision(4);
    cout << "Median time: " << times[2] << " microseconds" << endl;
    cout << "Minimum time: " << times[0] << " microseconds" << endl;
    cout << "Maximum time: " << times[4] << " microseconds" << endl;
}

void runLanguage(
    const string &title,
    const string &content,
    const string &pattern)
{
    cout << "\n================================\n";
    cout << title << endl;
    cout << "================================\n";

    Text byteText = toBytes(content);
    Text bytePattern = toBytes(pattern);

    Text unicodeText = toUnicode(content);
    Text unicodePattern = toUnicode(pattern);

    cout << "\n--- UTF-8 Bytes ---\n";

    benchmark("Naive", [&](long long &c)
              { return naiveSearch(byteText, bytePattern, c); }, byteText, bytePattern);

    benchmark("KMP", [&](long long &c)
              { return kmpSearch(byteText, bytePattern, c); }, byteText, bytePattern);

    benchmark("BMH", [&](long long &c)
              { return bmhSearch(byteText, bytePattern, c); }, byteText, bytePattern);

    benchmark("Library std::search", [&](long long &c)
              { return librarySearch(byteText, bytePattern, c); }, byteText, bytePattern);

    cout << "\n--- Unicode Code Points ---\n";

    benchmark("Naive", [&](long long &c)
              { return naiveSearch(unicodeText, unicodePattern, c); }, unicodeText, unicodePattern);

    benchmark("KMP", [&](long long &c)
              { return kmpSearch(unicodeText, unicodePattern, c); }, unicodeText, unicodePattern);

    benchmark("BMH", [&](long long &c)
              { return bmhSearch(unicodeText, unicodePattern, c); }, unicodeText, unicodePattern);

    benchmark("Library std::search", [&](long long &c)
              { return librarySearch(unicodeText, unicodePattern, c); }, unicodeText, unicodePattern);
}

int main()
{
    string arabic = readFile("data/arabic.txt");
    string english = readFile("data/english.txt");

    if (arabic.empty() || english.empty())
    {
        cout << "Error reading data files." << endl;
        return 1;
    }

    runLanguage("ARABIC TEXT", arabic, "الذكاء");
    runLanguage("ENGLISH TEXT", english, "Machine");
    return 0;
}
