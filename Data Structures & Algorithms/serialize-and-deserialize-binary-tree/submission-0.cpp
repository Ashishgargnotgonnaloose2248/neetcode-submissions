/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root){
        if(root == NULL){
            return "N,";
        }

        string ans = to_string(root->val)+',';

        ans += serialize(root->left);
        ans += serialize(root->right);

        return ans;
    }

    TreeNode* build(string &data, int &index){
        if(data[index] == 'N'){
            index += 2;
            return NULL;
        }

        int value = 0;

        while(data[index] != ','){
            value = value * 10 + (data[index]-'0');
            index++;
        }

        index++;

        TreeNode* root = new TreeNode(value);

        root->left = build(data, index);
        root->right = build(data, index);

        return root;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        int index = 0;
        return build(data,index);
    }
};
