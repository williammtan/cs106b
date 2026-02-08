int height(TreeNode* node) {
	if(node == nullptr) return 0;

	return 1+max(height(node->left), height(node->right))
}


void insert(StringNode*& front, int index, string value) {
	StringNode* ptr = front;
	for(int i=0;i<index-1;i++) {
		ptr = ptr->next;
	}
	ptr->next = new StringNode{value, ptr->next};
}

bool works(double x, double value, double threshold) {
	return abs(x-value) <= threshold;
}

void removeAllThreshold(DoubleNode*& front, double value, double threshold) {
	// move front until it works

	while(front != nullptr && !works(front->data, value, threshold)) {
		DoubleNode* trash = front;
		front = front->next;
		delete trash;
	}

	if(front != nullptr) {
		// now remove after front
		DoubleNode* ptr = front;
		while(ptr->next != nullptr) {
			if(!works(ptr->next->data, value, threshold)) {
				DoubleNode* trash = ptr->next;
				ptr->next = ptr->next->next;
				delete trash;
			} else {
				ptr = ptr->next;
			}
		}

		// DoubleNode* ptr = front->next;
		// DoubleNode* last = front;
		// while(ptr != nullptr) {
		// 	if(!works(ptr->data, value, threshold)) {
		// 		// remove
		// 		last->next = ptr->next;
		// 		delete ptr;
		// 	}
		// 	last = ptr;
		// 	ptr = ptr->next;
		// }
	}
}

