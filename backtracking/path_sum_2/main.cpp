/*
Given the root of a binary tree and an integer targetSum, return all root-to-leaf paths where the sum of the node values in the path equals targetSum. Each path should be returned as a list of the node values, not node references.

A root-to-leaf path is a path starting from the root and ending at any leaf node. A leaf is a node with no children.
*/

#include <iostream>
#include <vector>

using std::vector;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Solution {
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        vector<vector<int>> res = {};

        if (!root)
            return res;

        auto backtrack = [&res, targetSum] (auto&& self, vector<int> nums, TreeNode* node, int cur_sum)
        {
            for (int i = 0; i < nums.size(); i++)
            {
                std::cout << nums[i];
            }
            std::cout << "\n";
            // Base case
            if (!node->left && !node->right && cur_sum == targetSum)
            {
                vector<int> tmp(nums);
                res.push_back(tmp);
                return;
            }

            if (node->left)
            {
                auto left_val = node->left->val;


                nums.push_back(left_val);
                cur_sum += left_val;
                self(self, nums, node->left, cur_sum);
                cur_sum -= left_val;
                nums.pop_back();

            }

            if (node->right)
            {
                auto right_val = node->right->val;


                nums.push_back(right_val);
                cur_sum += right_val;
                self(self, nums, node->right, cur_sum);
                cur_sum -= right_val;
                nums.pop_back();
                
            }
        };

        backtrack(backtrack, {root->val}, root, root->val);

        return res;
    }
};

int main() 
{

    auto five = TreeNode(5);
    auto four = TreeNode(4);
    auto four_2 = TreeNode(4);
    auto eleven = TreeNode(11);
    auto seven = TreeNode(7);
    auto two = TreeNode(2);
    auto eight = TreeNode(8);
    auto thirteen = TreeNode(13);
    auto five_2 = TreeNode(5);
    auto one = TreeNode(1);

    auto root = &five;

    eleven.left = &seven;
    eleven.right = &two;
    four.left = &eleven;
    five.left = &four;

    four_2.left = &five_2;
    four_2.right = &one;
    eight.left = &thirteen;
    eight.right = &four_2;
    five.right = &eight;

    root = &five;


    auto sol = Solution();
    sol.pathSum(root, 22);

    return 0;
}
