
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <cstdint>

using namespace std;

using Text = vector<uint32_t>;

Text toBytes(const string& s) {
    Text result;

    for (unsigned char c : s) {
        result.push_back(c);
    }

    return result;
}

Text toUnicode(const string& s) {
    Text result;

    for (size_t i = 0; i < s.size();) {
        unsigned char c = s[i];
        uint32_t code = 0;
        size_t length = 0;

        if (c < 0x80) {
            code = c;
            length = 1;
        }
        else if ((c & 0xE0) == 0xC0) {
            code = c & 0x1F;
            length = 2;
        }
        else if ((c & 0xF0) == 0xE0) {
            code = c & 0x0F;
            length = 3;
        }
        else if ((c & 0xF8) == 0xF0) {
            code = c & 0x07;
            length = 4;
        }
        else {
            i++;
            continue;
        }

        if (i + length > s.size()) {
            break;
        }

        bool valid = true;

        for (size_t j = 1; j < length; j++) {
            unsigned char next = s[i + j];

            if ((next & 0xC0) != 0x80) {
                valid = false;
                break;
            }

            code = (code << 6) | (next & 0x3F);
        }

        if (valid) {
            result.push_back(code);
            i += length;
        } else {
            i++;
        }
    }

    return result;
}

struct Node {
    unordered_map<uint32_t, int> next;
    int failure = 0;
    int output = 0;
};

class AhoCorasick {
private:
    vector<Node> trie;

public:
    AhoCorasick() {
        trie.push_back(Node());
    }

    void insert(const Text& pattern) {
        int current = 0;

        for (uint32_t symbol : pattern) {
            if (!trie[current].next.count(symbol)) {
                int newNode = (int)trie.size();
                trie[current].next[symbol] = newNode;
                trie.push_back(Node());
            }

            current = trie[current].next[symbol];
        }

        trie[current].output++;
    }

    void build() {
        queue<int> q;

        for (auto edge : trie[0].next) {
            q.push(edge.second);
        }

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            for (auto edge : trie[current].next) {
                uint32_t symbol = edge.first;
                int child = edge.second;

                int failure = trie[current].failure;

                while (failure != 0 &&
                       !trie[failure].next.count(symbol)) {
                    failure = trie[failure].failure;
                }

                if (trie[failure].next.count(symbol)) {
                    failure = trie[failure].next[symbol];
                }

                trie[child].failure = failure;
                trie[child].output += trie[failure].output;

                q.push(child);
            }
        }
    }

    pair<int, long long> search(const Text& text) {
        int current = 0;
        int matches = 0;
        long long comparisons = 0;

        for (uint32_t symbol : text) {
            while (current != 0) {
                comparisons++;

                if (trie[current].next.count(symbol)) {
                    break;
                }

                current = trie[current].failure;
            }

            comparisons++;

            if (trie[current].next.count(symbol)) {
                current = trie[current].next[symbol];
            }

            matches += trie[current].output;
        }

        return {matches, comparisons};
    }
};

string readFile(const string& filename) {
    ifstream file(filename, ios::binary);

    if (!file) {
        cerr << "Cannot open file: " << filename << endl;
        return "";
    }

    stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

void runTest(
    const string& title,
    const string& content,
    const vector<string>& patterns,
    bool unicode
) {
    Text text = unicode ? toUnicode(content) : toBytes(content);

    AhoCorasick ac;

    for (const string& pattern : patterns) {
        Text converted = unicode ? toUnicode(pattern) : toBytes(pattern);
        ac.insert(converted);
    }

    ac.build();

    auto result = ac.search(text);

    cout << "\n" << title << endl;
    cout << "Number of matches: " << result.first << endl;
    cout << "Comparisons: " << result.second << endl;
}

int main() {
    string arabic = readFile("data/arabic.txt");
    string english = readFile("data/english.txt");

    if (arabic.empty() || english.empty()) {
        return 1;
    }

    vector<string> arabicPatterns = {
        "الذكاء",
        "البيانات",
        "الخوارزميات"
    };

    vector<string> englishPatterns = {
        "Machine",
        "data",
        "Algorithms"
    };

    runTest(
        "Arabic - UTF-8 Bytes",
        arabic,
        arabicPatterns,
        false
    );

    runTest(
        "Arabic - Unicode Code Points",
        arabic,
        arabicPatterns,
        true
    );

    runTest(
        "English - UTF-8 Bytes",
        english,
        englishPatterns,
        false
    );

    runTest(
        "English - Unicode Code Points",
        english,
        englishPatterns,
        true
    );

    return 0;
}
