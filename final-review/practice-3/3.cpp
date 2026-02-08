struct Cell {
	int value;
	Cell* next;
	Cell* prev;
};


void moveToFront(Cell*& front, Cell* toMove) {
	// (1) remove toMove, assume toMove != front?

	if(front == toMove) {
		return;
	}

	if(toMove->prev != nullptr) {
		toMove->prev->next = toMove->next;
	}
	if(toMove->next != nullptr) {
		toMove->next->prev = toMove->prev;
	}

	// (2) move toMove to the front
	front->prev = toMove;
	toMove->prev = nullptr;
	toMove->next = front;

	front = toMove;
}
