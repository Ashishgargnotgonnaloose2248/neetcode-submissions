
class Solution {
public:
    struct TrieNode {
        TrieNode* children[26];
        string word;

        TrieNode() {
            for (int i = 0; i < 26; i++) {
                children[i] = NULL;
            }
            word = "";
        }
    };

    TrieNode* root = new TrieNode();

    void insert(string word) {
        TrieNode* node = root;

        for (char ch : word) {
            int index = ch - 'a';

            if (node->children[index] == NULL) {
                node->children[index] = new TrieNode();
            }

            node = node->children[index];
        }

        node->word = word;
    }

    int directions[5] = {0, 1, 0, -1, 0};

    void dfs(vector<vector<char>>& board, int row, int col,
             TrieNode* node, vector<string>& result) {

        char ch = board[row][col];
        int index = ch - 'a';

        if (node->children[index] == NULL) {
            return;
        }

        node = node->children[index];

        if (node->word != "") {
            result.push_back(node->word);
            node->word = "";
        }

        board[row][col] = '#';

        int rows = board.size();
        int cols = board[0].size();

        for (int i = 0; i < 4; i++) {
            int newRow = row + directions[i];
            int newCol = col + directions[i + 1];

            if (newRow >= 0 && newRow < rows &&
                newCol >= 0 && newCol < cols &&
                board[newRow][newCol] != '#') {

                dfs(board, newRow, newCol, node, result);
            }
        }

        board[row][col] = ch;
    }

    vector<string> findWords(vector<vector<char>>& board,
                             vector<string>& words) {

        for (string word : words) {
            insert(word);
        }

        vector<string> result;

        int rows = board.size();
        int cols = board[0].size();

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                dfs(board, i, j, root, result);
            }
        }

        return result;
    }
};
