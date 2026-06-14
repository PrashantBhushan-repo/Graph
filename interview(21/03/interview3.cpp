/*Case 1: Preorder
Root → Left → Right

👉 You must print before going left

✔ So:

Visit node → then go left
🔷 Case 2: Inorder
Left → Root → Right

👉 You must print after finishing left

✔ So:

Go left → come back → then print  */




/*vvi:-
Preorder → print when going DOWN  
Inorder  → print when coming UP*/




#include <bits/stdc++.h>
using namespace std;

// node defintion:-

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;

    TreeNode() : val(NULL), left(nullptr), right(nullptr) {};
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {};
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {};
};

class Solution
{
public:
    // codding round version:-

    // time : O(N) : becz each node visited once
    // space: O(H) : in case of balace tree ln(No of node), in worst case : O(N): skewed tree

    vector<int> preorder1(TreeNode *root)
    {
        if(!root) return {};

        stack<TreeNode *> st;
        st.push(root);

        vector<int> res;

        while (!st.empty())
        {
            TreeNode *node = st.top();
            st.pop();
            res.push_back(node->val);

            if (node->right)
            {
                st.push(node->right);
            }
            if (node->left)
                st.push(node->left);
        }

        return res;
    }

    // interview version---> more deep  // only go firstly deep till leftmost==nullptr

    // time : O(N),space : O(H)

    // process node while going as much as possible left thne take node and move right:-

    vector<int> preorder2(TreeNode *root)
    {

        stack<TreeNode *> st;

        TreeNode *curr = root;
        vector<int> res;
        while (curr || !st.empty()) // any true we will traversse still
        {
            while (curr)
            {
                res.push_back(curr->val);
                st.push(curr);
                curr = curr->left;
            }
            curr = st.top();
            st.pop();
            curr = curr->right;
        }

        return res;
    }


    vector<int> morristraversalpreoreder(TreeNode *root){
           if(!root) return {};
        TreeNode *curr=root;
        vector<int> res;

        while(curr){

            if(!curr->left){
                res.push_back(curr->val);
                curr=curr->right;
            }
            else{
                TreeNode *prev=curr->left;

                while(prev->right && prev->right!=curr){
                    prev=prev->right;
                }

// make thread:-  

                if(!prev->right){
                    prev->right=curr;
                    res.push_back(curr->val);
                    curr=curr->left;
                }
                else {
                    prev->right=NULL;
                    curr=curr->right;
                }
            }
        }
    }
};

class solution{
    public:

    inorder1()    // go left as much as possible --> then preocess node---> then move right:
}






// postorder using 1 stack:




vector<int> postorderTraversal(TreeNode* root) {
    vector<int> result;

    // Stack to simulate recursion
    stack<TreeNode*> st;

    // Start from root
    TreeNode* curr = root;

    // Tracks last node that was processed
    TreeNode* lastVisited = NULL;

    // Run until all nodes are processed
    while (curr || !st.empty()) {

        // 🔹 STEP 1: Go as LEFT as possible
        if (curr) {
            st.push(curr);          // Save node to come back later
            curr = curr->left;      // Move left (because LEFT comes first in postorder)
        } 
        else {
            // 🔹 STEP 2: Check node at top (don’t remove yet)
            TreeNode* node = st.top();

            // 🔹 STEP 3: Decide → go RIGHT or PROCESS node

            // If right child exists AND not yet visited
            if (node->right && lastVisited != node->right) {

                // 👉 WHY?
                // Right subtree is still pending
                // Postorder = Left → Right → Root
                // So we must process RIGHT before ROOT

                curr = node->right; // Move to right subtree
            } 
            else {
                // 👉 WHY?
                // Either:
                // 1. No right child
                // 2. Right subtree already processed

                // So now:
                // Left ✔ and Right ✔ → safe to process ROOT

                result.push_back(node->val); // Process node

                lastVisited = node;          // Mark this node as processed

                st.pop();                   // Remove node from stack
            }
        }
    }

    return result;
}