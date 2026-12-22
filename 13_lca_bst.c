struct TreeNode* lowestCommonAncestor(struct TreeNode* root, struct TreeNode* p, struct TreeNode* q)
{
    int low = p->val < q->val ? p->val : q->val;
    int high = p->val < q->val ? q->val : p->val;

    while (root && (root->val < low || root->val > high))
        root = root->val < low ? root->right : root->left;

    return root;
}
