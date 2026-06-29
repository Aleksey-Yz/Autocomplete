#include <iostream>
#include <map>
#include <vector>
#include <string>

using namespace std;

struct TrieNode
{
    map<char, TrieNode*> children;
    bool isEndOfWord;

    TrieNode()
    {
        isEndOfWord = false;
    }
};

class Trie
{
private:
    TrieNode* root;

    void CollectWords(TrieNode* node,
        string currentWord,
        vector<string>& result)
    {
        if (node->isEndOfWord)
        {
            result.push_back(currentWord);
        }

        for (auto& pair : node->children)
        {
            CollectWords(pair.second,
                currentWord + pair.first,
                result);
        }
    }

public:
    Trie()
    {
        root = new TrieNode();
    }

    void Insert(const string& word)
    {
        TrieNode* current = root;

        for (char ch : word)
        {
            if (current->children.find(ch) ==
                current->children.end())
            {
                current->children[ch] = new TrieNode();
            }

            current = current->children[ch];
        }

        current->isEndOfWord = true;
    }

    vector<string> Autocomplete(const string& prefix)
    {
        TrieNode* current = root;

        for (char ch : prefix)
        {
            if (current->children.find(ch) ==
                current->children.end())
            {
                return {};
            }

            current = current->children[ch];
        }

        vector<string> result;

        CollectWords(current,
            prefix,
            result);

        return result;
    }
};

int main()
{
    Trie dictionary;

    vector<string> words =
    {
        "apple",
        "application",
        "apply",
        "banana",
        "band",
        "bank",
        "cat",
        "car",
        "care",
        "dog",
        "door",
        "egg"
        "elephant",
        "food",
        "fox",
        "fruit",
        "game",
        "grapes",
        "home",
        "horse"
    };

    for (const string& word : words)
    {
        dictionary.Insert(word);
    }

    cout << "Autocomplete suggestions\n";

    while (true)
    {
        cout << "\nEnter prefix (type exit o quit): ";

        string prefix;
        cin >> prefix;

        if (prefix == "exit")
        {
            break;
        }

        vector<string> suggestions =
            dictionary.Autocomplete(prefix);

        if (suggestions.empty())
        {
            cout << "No matches found.\n";
        }
        else
        {
            cout << "Matching words:\n";

            for (const string& word : suggestions)
            {
                cout << word << endl;
            }
        }
    }

    return 0;
}