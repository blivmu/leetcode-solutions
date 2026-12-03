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
class Solution {
public:
    vector<int> postorderTraversal(TreeNode* root) {

        // for this iteration of the traversal's recursion, currPO is the postorder traversal up to this point
        vector<int> currPO;

        // check if root doesn't exist (only happens if function was called on an empty tree)
        if(root == nullptr)
        {
            return currPO;
        }

        // vector to hold the PO traversal for the left subtree
        vector<int> leftTraversal;
        if(root->left != nullptr)
        {
            leftTraversal = postorderTraversal(root->left);
        }

        // vector to hold the PO traversal for the right subtree
        vector<int> rightTraversal;
        if(root->right != nullptr)
        {
            rightTraversal = postorderTraversal(root->right);
        }

        // combine the PO traversals for the left + right subtrees
        currPO.insert(currPO.end(), leftTraversal.begin(), leftTraversal.end());
        currPO.insert(currPO.end(), rightTraversal.begin(), rightTraversal.end());

        // then add this current node's value to the end of the curr. PO traversal
        currPO.push_back(root->val);
        
        // and return the traversal AFTER this current node in postorder
        return currPO;
    }
};
