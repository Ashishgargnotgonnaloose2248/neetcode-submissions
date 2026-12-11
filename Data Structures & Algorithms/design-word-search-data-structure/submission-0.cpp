
class WordDictionary {
public:
    struct TrieNode {
        TrieNode* children[26];
        bool isEnd;

        TrieNode() {
            for(int i = 0; i < 26; i++) {
                children[i] = NULL;
            }
            isEnd = false;
        }
    };

    TrieNode* root;

    WordDictionary() {
        root = new TrieNode();
    }

    void addWord(string word) {
        TrieNode* node = root;

        for(int i = 0; i < word.length(); i++) {
            int index = word[i] - 'a';

            if(node->children[index] == NULL) {
                node->children[index] = new TrieNode();
            }

            node = node->children[index];
        }

        node->isEnd = true;
    }

    bool search(string word) {
        return dfs(root, word, 0);
    }

    bool dfs(TrieNode* node, string word, int index) {
        if(index == word.length()) {
            return node->isEnd;
        }

        if(word[index] == '.') {
            for(int i = 0; i < 26; i++) {
                if(node->children[i] != NULL) {
                    if(dfs(node->children[i], word, index + 1)) {
                        return true;
                    }
                }
            }
            return false;
        }

        int position = word[index] - 'a';

        if(node->children[position] == NULL) {
            return false;
        }

        return dfs(node->children[position], word, index + 1);
    }
};
