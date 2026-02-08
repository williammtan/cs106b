struct ListNode {
	int data;
	ListNode *next;
};


ListNode* reverse(ListNode* front) {
	while(front->next != nullptr) {
		front->next->next = front;
		front = front->next;
	}
	return front;
}

ListNode *mergeListsAndReverse(ListNode *listA, ListNode *listB) {
	listA = reverse(listA);
	listB = reverse(listB);

	// get end of B
	ListNode* ptr = listB;
	while(ptr->next != nullptr) {
		ptr = ptr->next;
	}
	ptr->next = listA;
	return listB;
}
