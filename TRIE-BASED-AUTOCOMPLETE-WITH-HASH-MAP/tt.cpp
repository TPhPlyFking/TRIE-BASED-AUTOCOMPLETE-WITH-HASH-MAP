#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <fstream>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;

string normalize(const string& s) {
    string res;
    for (char c : s) {
        if ('a' <= c && c <= 'z') res.push_back(c);
        else if ('A' <= c && c <= 'Z') res.push_back(c - 'A' + 'a');
    }
    return res;
}

class UniversalHashMap {
private:
    static const int P = 1000000007;
    int m;
    int a, b;
    vector<vector<pair<char, int>>> table;

    int hashFunc(char key) const {
        return ((1LL * a * key + b) % P) % m;
    }

    void rehash() {
        int old_m = m;
        m *= 2;
        vector<vector<pair<char, int>>> old = table;
        table.clear();
        table.resize(m);

        for (int i = 0; i < old_m; i++) {
            for (auto& p : old[i]) {
                int idx = hashFunc(p.first);
                table[idx].push_back(p);
            }
        }
    }

public:
    UniversalHashMap(int size = 16) : m(size) {
        table.resize(m);
        static mt19937 rng(
            (unsigned)chrono::high_resolution_clock::now()
            .time_since_epoch().count()
        );
        uniform_int_distribution<int> dist(1, P - 1);
        a = dist(rng);
        b = dist(rng);
    }

    bool contains(char key) const {
        int idx = hashFunc(key);
        for (auto& p : table[idx]) {
            if (p.first == key) return true;
        }
        return false;
    }

    int get(char key) const {
        int idx = hashFunc(key);
        for (auto& p : table[idx]) {
            if (p.first == key) return p.second;
        }
        return -1;
    }

    void put(char key, int value) {
        int idx = hashFunc(key);
        for (auto& p : table[idx]) {
            if (p.first == key) {
                p.second = value;
                return;
            }
        }
        table[idx].push_back({ key, value });
        if ((int)table[idx].size() > 4) {
            rehash();
        }
    }
};

class TrieNode {
public:
    bool isEnd;
    vector<unique_ptr<TrieNode>> children;
    UniversalHashMap next;

    TrieNode() : isEnd(false), next(16) {}
};

class Trie {
private:
    unique_ptr<TrieNode> root;

    void dfs(TrieNode* node,
        string& current,
        vector<string>& result,
        int k) {
        if ((int)result.size() >= k) return;

        if (node->isEnd) {
            result.push_back(current);
        }

        for (int i = 0; i < (int)node->children.size(); i++) {
            for (char c = 'a'; c <= 'z'; c++) {
                if (node->next.contains(c) &&
                    node->next.get(c) == i) {
                    current.push_back(c);
                    dfs(node->children[i].get(),
                        current, result, k);
                    current.pop_back();
                    break;
                }
            }
        }
    }

public:
    Trie() {
        root = make_unique<TrieNode>();
    }

    void insert(const string& word) {
        string s = normalize(word);
        TrieNode* cur = root.get();

        for (char c : s) {
            if (!cur->next.contains(c)) {
                int idx = cur->children.size();
                cur->children.push_back(make_unique<TrieNode>());
                cur->next.put(c, idx);
            }
            cur = cur->children[cur->next.get(c)].get();
        }
        cur->isEnd = true;
    }

    bool startsWith(const string& prefix) const {
        string p = normalize(prefix);
        TrieNode* cur = root.get();

        for (char c : p) {
            if (!cur->next.contains(c)) return false;
            cur = cur->children[cur->next.get(c)].get();
        }
        return true;
    }

    vector<string> suggest(const string& prefix, int k = 5) {
        string p = normalize(prefix);
        TrieNode* cur = root.get();

        for (char c : p) {
            if (!cur->next.contains(c)) return {};
            cur = cur->children[cur->next.get(c)].get();
        }

        vector<string> result;
        string current = p;
        dfs(cur, current, result, k);
        return result;
    }
};

int main() {
    ifstream fin("testin.txt");
    ofstream fout("testout.txt");

    if (!fin.is_open()) {
        cout << "Cannot open input.txt\n";
        return 0;
    }

    Trie trie;

    int n;
    fin >> n;
    fin.ignore();

    for (int i = 0; i < n; i++) {
        string word;
        getline(fin, word);
        trie.insert(word);
    }

    int q;
    fin >> q;

    while (q--) {
        string prefix;
        int k;
        fin >> prefix >> k;

        auto res = trie.suggest(prefix, k);

        fout << "Query: " << prefix << "\n";
        for (auto& s : res) {
            fout << s << " ";
        }
        fout << "\n\n";
    }

    fin.close();
    fout.close();

    return 0;
}

