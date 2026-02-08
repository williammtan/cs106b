class CuteQ {
	public:
		CuteQ(int capacity);
		~CuteQ();
		int size() const;
		void enqueue(string student);
		string dequeue();
	private:
		void swapElements(int index1, int index2);
		string* arr;
		int _capacity;
		int _length;
};

CuteQ::CuteQ(int capacity) {
	_capacity = capacity;
	_length = 0;
	arr = new string[capacity];
}

CuteQ::~CuteQ() {
	delete[] arr;
}

int CuteQ::size() const {
	return _length;
}

void CuteQ::enqueue(string student) {
	arr[_length] = student;
	_length++;
}


void CuteQ::dequeue() {
	if(_length == 0) {
		throw "CuteQ is empty!";
	}
	string del = arr[0];
	arr[0] = ""; // l=4 ["",1,2,3,""]
	for(int i=0;i<_length-1;i++) {
		swapElements(i,i+1);
	}
	_length--;
	return del;
}
