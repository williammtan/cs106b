// section.h

class Section {
	public:
		Section(int capacity, string time);
		~Section();
		bool tryAddStudent(Student s);
		Student getStudent(int index);
		void swap(int index1, int index2);
	private:
		Student[] _students;
		int[] _studentPreferences;
		int _capacity;
		int _numStudents;
		int _time;
		int getStudentPreference(Student s);
		void insertStudentIndex(Student s, int index);
};

// student.cpp

struct Student {
	string name;
	int suid;
	// The Vector is formatted such that index 0 holds the student's top preference, index 1 holds the students 2nd preference, etc.
	Vector<string> preferences;
};

// section.cpp

Section::Section(int capacity, string time) {
	_capacity = capacity;
	_time = time;
	_numStudents = 0;
	_students = new int[capacity];
	_studentPreferences = new int[capacity];
}

Section::~Section() {
	delete[] _students;
}

bool Section::tryAddStudent(Student s) {
	if(_numStudents == _capacity) {
		return false;
	}

	int studentPreference = getStudentPreference(s);

	if(studentPreference == -1) {
		return false;
	}

	int i=0;
	for(i;i<_numStudents;i++) {
		if(_studentPreferences[i] < s.preferences) {
			break;
		}
	}
	insertStudentIndex(s, i);
}

int Section::getStudentPreference(Student s) {
	// returns the preference value (-1 if it doesn't exist in the top 3)
	for(int i=0;i<min(3, s.preferences.size());i++) {
		if(s.preferences[i] == _time) {
			return i;
		}
	}
	return -1;
}

void insertStudentIndex(Student s, int index) {
	// insert s into index and shift everything to the right of it
	for(int i=_numStudents-1;i>=index;i--) {
		_students[i+1] = _students[i];
		_studentPreferences[i+1] = _studentPreferences[i];
	}
	_students[index] = s;
	_studentPreferences[index] = s.preferences;
}

Student getStudent(int index) {
	if(index >= _numStudents || index < 0) {
		throw "Invalid index!";
	}
	return _students[index];
}

