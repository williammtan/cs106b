struct ListNode {
	int data; /* Data stored in the node. */
	ListNode* next; /* Pointer to next node in the list. */

	// default constructor, does not initialize
	ListNode() {}

	// two-arg constructor
	ListNode(int d, ListNode* n) {
		data = d;
		next = n;
	}
};

void addToEnd(ListNode*& front, ListNode* node) {
	node->next = nullptr;
	if(front == nullptr) {
		front = node;
	} else {
		ListNode* ptr = front;
		while(ptr->next != nullptr) {
			ptr = ptr->next;
		}
		ptr->next = node;
	}
}

ListNode* listDivisibleBy(ListNode*& front, int divisor) {
	ListNode* divisibleList = nullptr;
	ListNode* nonDivisibleList = nullptr;

	ListNode* ptr = front;
	while(ptr != nullptr) {
		ListNode* next = ptr->next;
		if(ptr->data % divisor == 0) {
			addToEnd(divisibleList, ptr);
		} else {
			addToEnd(nonDivisibleList, ptr);
		}
		ptr = next;
	}

	front = nonDivisibleList;

	return divisibleList;
}