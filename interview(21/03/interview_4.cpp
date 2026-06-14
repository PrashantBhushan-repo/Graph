
#include<bits/stdc++.h>
using namespace std;
class solution{
   public:


  vector<int> preorder(TreeNode *root){


        if(!root) return {};

        TreeNode *curr=root;
vector<int> res;
        while(curr){
             
            if(!curr->left){
                res.push_back(curr->val);
                curr=curr->right;
            }
            else {

                // predecessor search:-
                 TreeNode *prev=curr->left;

                 while(prev->right && prev->right!=curr ){
                    prev=prev->right;
                 }

                 if(!prev->right){
                    prev->right=curr;
                    res.push_back(curr->val);
                    curr=curr->left;
                 }

                 else {
                    prev->right=NULL:
                    curr=curr->right;
                 }
            }

            return res;

        }
  }

       

}
 