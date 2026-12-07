#include <iostream>
#include "structures/FullTree.h"

using namespace std;

int addToSearchTree(TreeNode *&root, int value)
{
    if (root == nullptr)
    {
        root = new TreeNode{value, nullptr, nullptr};
        return 1;
    }

    TreeNode *current = root;
    int depth = 1;

    while (true)
    {
        if (value == current->info)
            return 0;

        depth++;

        if (value < current->info)
        {
            if (current->left == nullptr)
            {
                current->left = new TreeNode{value, nullptr, nullptr};
                return depth;
            }
            current = current->left;
        }
        else
        {
            if (current->right == nullptr)
            {
                current->right = new TreeNode{value, nullptr, nullptr};
                return depth;
            }
            current = current->right;
        }
    }
}

void clearSearchTree(TreeNode *root)
{
    if (root == nullptr)
        return;

    clearSearchTree(root->left);
    clearSearchTree(root->right);
    delete root;
}

int main()
{
    TreeNode *root = nullptr;
    int value;
    bool first = true;

    while (cin >> value && value != 0)
    {
        int depth = addToSearchTree(root, value);

        if (depth != 0)
        {
            if (!first)
                cout << " ";
            cout << depth;
            first = false;
        }
    }

    cout << endl;
    clearSearchTree(root);
    return 0;
}
