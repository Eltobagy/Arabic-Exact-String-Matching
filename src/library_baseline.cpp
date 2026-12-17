
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdint>

using namespace std;

string readFile(const string &filename)
{
    ifstream file(filename, ios::binary);
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

vector<uint32_t> toUnicode(const string &s)
{
    vector<uint32_t> result;

    for (size_t i = 0; i < s.size();)
    {
        unsigned char c = s[i];
        uint32_t code;
        size_t len;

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

int countByteMatches(const string &text, const string &pattern)
{
    int count = 0;
    size_t pos = 0;

    while ((pos = text.find(pattern, pos)) != string::npos)
    {
        count++;
        pos++;
    }

    return count;
}

int countUnicodeMatches(
    const vector<uint32_t> &text,
    const vector<uint32_t> &pattern)
{
    if (pattern.empty())
        return 0;

    int count = 0;
    auto start = text.begin();

    while (start != text.end())
    {
        auto found = search(start, text.end(),
                            pattern.begin(), pattern.end());

        if (found == text.end())
            break;

        count++;
        start = found + 1;
    }

    return count;
}

int main()
{
    string arabic = readFile("data/arabic.txt");
    string english = readFile("data/english.txt");

    vector<string> arabicPatterns = {
        "الذكاء", "البيانات", "الخوارزميات"};

    vector<string> englishPatterns = {
        "Machine", "data", "Algorithms"};

    cout << "===== Library Baseline =====\n";

    cout << "\nArabic - UTF-8 Bytes\n";
    for (const auto &p : arabicPatterns)
        cout << p << ": " << countByteMatches(arabic, p) << endl;

    cout << "\nArabic - Unicode Code Points\n";
    auto arabicText = toUnicode(arabic);

    for (const auto &p : arabicPatterns)
        cout << p << ": "
             << countUnicodeMatches(arabicText, toUnicode(p))
             << endl;

    cout << "\nEnglish - UTF-8 Bytes\n";
    for (const auto &p : englishPatterns)
        cout << p << ": " << countByteMatches(english, p) << endl;

    cout << "\nEnglish - Unicode Code Points\n";
    auto englishText = toUnicode(english);

    for (const auto &p : englishPatterns)
        cout << p << ": "
             << countUnicodeMatches(englishText, toUnicode(p))
             << endl;

    return 0;
}
