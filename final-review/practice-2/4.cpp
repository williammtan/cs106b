struct TreeNode {
	int data;
	TreeNode *left;
	TreeNode *right;

	// default constructor does not initialize
	TreeNode() {}

	// 3-arg constructor sets fields from arguments
	TreeNode(int d, TreeNode* l, TreeNode* r) {
		data = d;
		left = l;
		right = r;
	}
};

int diffMaxMinBst(TreeNode *root) {
	TreeNode* ptr = root
	while(ptr->left != nullptr) {
		ptr = ptr->left;
	}
	int minValue = ptr->data;

	ptr = root
	while(ptr->right != nullptr) {
		ptr = ptr->right;
	}
	int maxValue = ptr->data;

	return maxValue - minValue;
}


int diffMaxMinNonBst(TreeNode *root) {
	int minValue = root->data;
	int maxValue = root->data;
	diffMaxMinNonBstHelper(root, minValue, maxValue);
	return maxValue - minValue;
}

int diffMaxMinNonBstHelper(TreeNode *node, int &minValue, int &maxValue) {
	if(node == nullptr) return;

	minValue = min(minValue, node->data);
	maxValue = min(minValue, node->data);

	diffMaxMinNonBstHelper(node->left, minValue, maxValue);
	diffMaxMinNonBstHelper(node->right, minValue, maxValue);
}

TreeNode *balancedBstFromSortedVec(Vector sortedVec) {
	return balancedBstFromSortedVec(sortedVec, 0, sortedVec.size()-1);
}

TreeNode* balancedBstFromSortedVec(Vector sortedVec, int i, int j) {
	TreeNode* node = new TreeNode;;
	if(i == j) {
		node->data = sortedVec[i];
	} else {
		int midIdx = (i+j)/2; // i=1,j=2
		node->data = sortedVec[midIdx];
		node->left = balancedBstFromSortedVec(sortedVec, i, midIdx-1); // i,i
		node->right = balancedBstFromSortedVec(sortedVec, midIdx+1, j); // j,j
	}
	return node;
}





