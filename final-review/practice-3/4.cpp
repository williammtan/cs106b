int highestSiblingProduct(TreeNode *root) {
	if(root == nullptr) {
		return 0;
	}

	int maxValue = 0;
	if(root->left != nullptr && root->right != nullptr) {
		// 2 children
		maxValue = max(maxValue, (root->left->data)*(root->right->data));
	}
	// recurse on children
	maxValue = max(maxValue, highestSiblingProduct(root->left));
	maxValue = max(maxValue, highestSiblingProduct(root->right));

	return maxValue;
}

struct TernaryNode {
	int data;
	TreeNode *left;
	TreeNode *middle;
	TreeNode *right;
};

int sumNodes(TernaryNode *root) {
	if(root == nullptr) {
		return 0;
	}

	return root->data + sumNodes(root->left) + sumNodes(root->middle) + sumNodes(root->right);
}