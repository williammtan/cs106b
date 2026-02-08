// bst.h
#pragma once
struct BST_Node {
	int data;
	BST_Node *left;
	BST_Node *right;
};
class BST {
	public:
		BST(); // constructor
		~BST(); // destructor
		// insert value into BST, ignoring duplicates
		void insert(int value);
		// removes all nodes less than min and greater than max
		void removeOutOfRangeNodes(int min, int max);
		// prints the in-order representation of the tree
		// in the following form:
		// 1,2,3,4
		// with an endl after the list of values.
		void printTreeInOrder();
	private:
		BST_Node *root;
		// helper function for insert
		void insert(BST_Node *&n, int value);
		// cleans up the BST
		void deleteTree(BST_Node *n);
		// add more private functions if needed
		void removeOutOfRangeNodesHelper(BST_Node *n, int min, int max);
		void deleteNode(BST_Node *n);
		void printTreeInOrderHelper(BST_Node *n);
};


// bst.cpp
BST::BST() { // constructor
	root = nullptr;
}

BST::~BST() { // destructor
	deleteTree(root);
}

void BST::insert(int value) {
	insert(root, value); // insert value into that ptr
}

void BST::insert(BST_Node *&n, int value) {
	if(n == nullptr) {
		BST_Node* newNode = new BST_Node;
		n->data = value;
		n->left = nullptr;
		n->right = nullptr;
		n = newNode;
	} else {
		if(value < ptr->data) {
			insert(n->left, value);
		} else if (value > ptr->data) {
			insert(n->right, value);
		}
	}
}

void BST::removeOutOfRangeNodes(int min, int max) {
	// PLAN: call helper
	removeOutOfRangeNodesHelper(root, min, max);
}

BST_Node BST::removeOutOfRangeNodesHelper(BST_Node*& n, int min, int max) {
	if(n == nullptr) return;

	n->right = removeOutOfRangeNodesHelper(n->right, min, max);
	n->left = removeOutOfRangeNodesHelper(n->left, min, max);

	if(n->data < min) {
		// remove n and everything on its left (replace by right)
		BST_Node* trash = n;
		n = n->right;
		delete trash;
	}
	if(n->data > max) {
		// remove n and everything on its right (replace by left)
		BST_Node* trash = n;
		n = n->left;
		delete trash;
	}

	return n;
}


void BST::printTreeInOrder() {
	Vector<int> arr;
	printTreeInOrderHelper(root, arr);
	for(int i=0;i<arr.size()-1;i++) {
		cout << arr[i] << ",";
	}
	cout << arr[arr.size()-1] << endl;
}

void BST::printTreeInOrderHelper(BST_Node *n, Vector<int> arr) {
	if(n == nullptr) return;

	// left, mid, right
	printTreeInOrderHelper(n->left);
	arr.add(n->data);
	printTreeInOrderHelper(n->right);
}


void BST::deleteTree(BST_Node *n) {
	if(n == nullptr) return;

	deleteTree(n->left);
	deleteTree(n->right);
	delete n;
}





