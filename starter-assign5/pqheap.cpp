#include "pqheap.h"
#include "error.h"
#include "random.h"
#include "strlib.h"
#include "datapoint.h"
#include "SimpleTest.h"
using namespace std;

const int INITIAL_CAPACITY = 10;
const int NONE = -1; // used as sentinel index

/*
 * The constructor initializes all of the member variables needed for
 * an instance of the PQHeap class. The allocated capacity
 * is initialized to a starting constant and a dynamic array of that
 * size is allocated. The count of filled slots is initially zero.
 */
PQHeap::PQHeap() {
    _numAllocated = INITIAL_CAPACITY;
    _elements = new DataPoint[_numAllocated](); // add parens to zero new memory
    _numFilled = 0;
}

/* The destructor is responsible for cleaning up any resources
 * used by this instance of the PQHeap class. The array
 * memory that was allocated for the PQHeap is deleted here.
 */
PQHeap::~PQHeap() {
    delete[] _elements;
}


/* Enqueues an element into the heap tree structure,
 * first inserts into the end of the array then
 * bubbles up recursively by swapping with it's parent
 * if it is not in order (must be parent < child).
 */
void PQHeap::enqueue(DataPoint elem) {
    insertIntoEnd(elem);
    bubbleUp(_numFilled-1);
}

/* Takes the front of the heap structure
 * which has the lowest priority.
 */
DataPoint PQHeap::peek() const {
    if (isEmpty()) {
        error("Cannot access front element of empty pqheap!");
    }
    return _elements[0];
}

/*
 * Removes the front and adds the last to the front,
 * then runs bubble down to fix the min heap structure
 */
DataPoint PQHeap::dequeue() {
    DataPoint front = peek();
    swapElements(0, size()-1);
    _numFilled--;
    bubbleDown(0);
    return front;
}

/*
 * Returns true if the queue contains no elements, false otherwise
 */
bool PQHeap::isEmpty() const {
    return size() == 0;
}

/*
 * The count of enqueued elements is tracked in the
 * member variable _numFilled.
 */
int PQHeap::size() const {
    return _numFilled;
}

/*
 * Updates internal state to reflect that the queue is empty, i.e. count
 * of filled slots is reset to zero. The array memory stays allocated
 * at current capacity. The entries in the element array do not need to
 * be cleared; those slots will be overwritten when additional values
 * are enqueued.
 */
void PQHeap::clear() {
    _numFilled = 0;
}

/*
 * Prints the contents of internal array for debugging purposes.
 */
void PQHeap::printDebugInfo(string msg) const {
    cout << msg << endl;
    for (int i = 0; i < size(); i++) {
        cout << "[" << i << "] = " << _elements[i] << endl;
    }
}

/*
 * We strongly recommend implementing this helper function, which
 * should traverse the heap array and ensure that the heap property
 * holds for all elements in the array. If elements are found that
 * violate the heap property, an error should be thrown.
 */
void PQHeap::validateInternalState() const {
    /*
     * If there are more elements than spots in the array, we have a problem.
     */
    if (_numFilled > _numAllocated) error("Too many elements in not enough space!");

    if(_numFilled > 0) {
        validateInternalStateHelper(0);
    }
}

void PQHeap::validateInternalStateHelper(int index) const {
    int leftChild = getLeftChildIndex(index);
    int rightChild = getRightChildIndex(index);
    if(leftChild != NONE) {
        if(_elements[index].priority > _elements[leftChild].priority) {
            printDebugInfo("validateInternalState");
            error("PQHeap has elements out of order at index " + integerToString(leftChild));
        }
        validateInternalStateHelper(leftChild);
    }
    if(rightChild != NONE) {
        if(_elements[index].priority > _elements[rightChild].priority) {
            printDebugInfo("validateInternalState");
            error("PQHeap has elements out of order at index " + integerToString(rightChild));
        }
        validateInternalStateHelper(rightChild);
    }
}

/*
 * We strongly recommend implementing this helper function, which
 * calculates the index of the element that is the parent of the
 * specified child index. If this child has no parent, return
 * the sentinel value NONE.
 */
int PQHeap::getParentIndex(int child) const {
    if(child == 0) {
        return NONE;
    }
    return (child-1)/2;
}

/*
 * We strongly recommend implementing this helper function, which
 * calculates the index of the element that is the left child of the
 * specified parent index. If this parent has no left child, return
 * the sentinel value NONE.
 */
int PQHeap::getLeftChildIndex(int parent) const {
    int child = 2*parent+1;
    if(child >= _numFilled) {
        return NONE;
    }
    return child;
}

/*
 * We strongly recommend implementing this helper function, which
 * calculates the index of the element that is the right child of the
 * specified parent index. If this parent has no right child, return
 * the sentinel value NONE.
 */
int PQHeap::getRightChildIndex(int parent) const {
    int child = 2*parent+2;
    if(child >= _numFilled) {
        return NONE;
    }
    return child;
}

/*
 * We strongly recommend implementing this helper function that swaps
 * array elements. There is a swapElements member function implemented
 * in PQAarray that you start from. Be sure to include error bounds-checking
 * it is an invaluable defense against indexing mistakes!
 */
void PQHeap::swapElements(int indexA, int indexB) {
    validateIndex(indexA);
    validateIndex(indexB);
    DataPoint tmp = _elements[indexA];
    _elements[indexA] = _elements[indexB];
    _elements[indexB] = tmp;
}

/*
 * This private member function is a helper that confirms that index
 * is in within range of the filled portion of the element array,
 * raising an error if the index is invalid.
 */
void PQHeap::validateIndex(int index) {
    if (index < 0 || index >= _numFilled) error("Invalid index " + integerToString(index));
}

void PQHeap::insertIntoEnd(DataPoint elem) {
    // resize 2x
    if(_numFilled == _numAllocated) {
        resize(_numAllocated*2);
    }

    _elements[_numFilled] = elem;
    _numFilled++;
}

void PQHeap::resize(int newSize) {
    DataPoint *newElements = new DataPoint[newSize];
    for(int i=0;i<_numFilled;i++) {
        newElements[i] = _elements[i];
    }
    delete [] _elements;
    _elements = newElements;
    _numAllocated = newSize;
}

void PQHeap::bubbleUp(int index) {
    int parent = getParentIndex(index);
    if(parent != NONE && _elements[parent].priority > _elements[index].priority) {
        swapElements(index, parent);
        bubbleUp(parent);
    }
}

void PQHeap::bubbleDown(int index) {
    int leftChild = getLeftChildIndex(index);
    int rightChild = getRightChildIndex(index);

    int indexToSwap = -1;
    double childValue = numeric_limits<double>::infinity();

    if(leftChild != NONE) {
        if(_elements[leftChild].priority < _elements[index].priority) {
            // needs to be swapped
            indexToSwap = leftChild;
            childValue = _elements[leftChild].priority;
        }
    }

    if(rightChild != NONE) {
        if(_elements[rightChild].priority < _elements[index].priority) {
            // needs to be swapped
            if(_elements[rightChild].priority < childValue) {
                indexToSwap = rightChild;
                childValue = _elements[rightChild].priority;
            }
        }
    }
    if(indexToSwap != -1) {
        swapElements(index, indexToSwap);
        bubbleDown(indexToSwap);
    }
}


STUDENT_TEST("PQArray, enqueue only, validate at every step") {
    PQHeap pq;

    pq.enqueue({ "e", 2.718 });
    pq.validateInternalState();
    pq.enqueue({ "pi", 3.14 });
    pq.validateInternalState();
    pq.enqueue({ "phi", 1.618 });
    pq.validateInternalState();
    EXPECT_EQUAL(pq.size(), 3);
}

STUDENT_TEST("Draw question 11-13 double dequeue") {
    PQHeap pq;

    pq.enqueue({ "R", 4 });
    pq.validateInternalState();
    pq.enqueue({ "A", 5 });
    pq.validateInternalState();
    pq.enqueue({ "B", 3 });
    pq.validateInternalState();
    pq.enqueue({ "K", 7 });
    pq.validateInternalState();
    pq.enqueue({ "G", 2 });
    pq.validateInternalState();
    pq.enqueue({ "V", 9 });
    pq.validateInternalState();
    pq.enqueue({ "T", 1 });
    pq.validateInternalState();
    pq.enqueue({ "O", 8 });
    pq.validateInternalState();
    pq.enqueue({ "S", 6 });
    pq.validateInternalState();

    pq.printDebugInfo("print enqueue");

    pq.dequeue();
    pq.validateInternalState();
    pq.dequeue();
    pq.validateInternalState();
    pq.printDebugInfo("print after 2x dequeue");
}

STUDENT_TEST("PQHeap example from writeup") {
    PQHeap pq;

    pq.enqueue( { "Zoe", -3 } );
    pq.enqueue( { "Elmo", 10 } );
    pq.enqueue( { "Bert", 6 } );
    EXPECT_EQUAL(pq.size(), 3);
    pq.printDebugInfo("After enqueue 3 elements");

    pq.enqueue( { "Kermit", 5 } );
    EXPECT_EQUAL(pq.size(), 4);
    pq.printDebugInfo("After enqueue one more");

    DataPoint removed = pq.dequeue();
    DataPoint expected = { "Zoe", -3 };
    EXPECT_EQUAL(removed, expected);
    pq.printDebugInfo("After dequeue one");
}

STUDENT_TEST("PQHeap, enqueue only, validate at every step") {
    PQHeap pq;

    pq.enqueue({ "e", 2.718 });
    pq.validateInternalState();
    pq.enqueue({ "pi", 3.14 });
    pq.validateInternalState();
    pq.enqueue({ "phi", 1.618 });
    pq.validateInternalState();
    EXPECT_EQUAL(pq.size(), 3);
}

STUDENT_TEST("PQHeap: operations size/isEmpty/clear") {
    PQHeap pq;

    EXPECT(pq.isEmpty());
    pq.clear();
    EXPECT_EQUAL(pq.isEmpty(), pq.size() == 0);
    pq.enqueue({ "", 7 });
    EXPECT_EQUAL(pq.size(), 1);
    pq.enqueue({ "", 5 });
    EXPECT_EQUAL(pq.size(), 2);
    pq.enqueue({ "", 5 });
    EXPECT_EQUAL(pq.size(), 3);
    pq.clear();
    pq.validateInternalState();
    EXPECT(pq.isEmpty());
    EXPECT_EQUAL(pq.size(), 0);
}

STUDENT_TEST("PQHeap: dequeue or peek on empty pqueue raises error") {
    PQHeap pq;
    DataPoint point = { "Programming Abstractions", 106 };

    EXPECT(pq.isEmpty());
    EXPECT_ERROR(pq.dequeue());
    EXPECT_ERROR(pq.peek());

    pq.enqueue(point);
    pq.dequeue();
    EXPECT_ERROR(pq.dequeue());
    EXPECT_ERROR(pq.peek());

    pq.enqueue(point);
    pq.clear();
    EXPECT_ERROR(pq.dequeue());
    EXPECT_ERROR(pq.peek());
}

STUDENT_TEST("PQHeap, dequeue, validate at every step") {
    PQHeap pq;

    pq.enqueue({ "e", 2.718 });
    pq.enqueue({ "pi", 3.14 });
    pq.enqueue({ "phi", 1.618 });

    for (int i = 0; i < 3; i++) {
        pq.dequeue();
        pq.validateInternalState();
    }
}

STUDENT_TEST("PQHeap, test enlarge array memory") {
    for (int size = 5; size <= 500; size *= 5) {
        PQHeap pq;

        for (int i = 1; i <= size; i++) {
            pq.enqueue({"", double(i) });
        }
        pq.validateInternalState();

        for (int i = 1; i <= size; i++) {
            DataPoint expected = {"", double(i) };
            EXPECT_EQUAL(pq.dequeue(), expected);
        }
    }
}

STUDENT_TEST("PQHeap, sequence of mixed operations") {
    PQHeap pq;
    int size = 30;
    double val = 0;

    for (int i = 0; i < size; i++) {
        pq.enqueue({"", --val });
    }
    val = 0;
    for (int i = 0; i < pq.size(); i++) {
        DataPoint front = pq.peek();
        EXPECT_EQUAL(pq.dequeue(), front);
        pq.enqueue( { "", ++val });
    }
    EXPECT_EQUAL(pq.size(), size);
    val = 0;
    while (!pq.isEmpty()) {
        DataPoint expected = { "", ++val };
        EXPECT_EQUAL(pq.dequeue(), expected);
    }
}

STUDENT_TEST("PQHeap stress test, cycle many random elements in and out") {
    PQHeap pq;
    int n = 0, maxEnqueues = 1000;
    double sumEnqueued = 0, sumDequeued = 0;

    setRandomSeed(42); // make test behavior deterministic

    DataPoint mostUrgent = { "", 0 };
    pq.enqueue(mostUrgent);
    while (true) {
        if (++n < maxEnqueues && randomChance(0.9)) {
            DataPoint elem = { "", randomInteger(-10, 10) + 0.5 };
            if (elem.priority < mostUrgent.priority) {
                mostUrgent = elem;
            }
            sumEnqueued += elem.priority;
            pq.enqueue(elem);
        } else {
            DataPoint elem = pq.dequeue();
            sumDequeued += elem.priority;
            EXPECT_EQUAL(elem, mostUrgent);
            if (pq.isEmpty()) break;
            mostUrgent = pq.peek();
        }
    }
    EXPECT_EQUAL(sumEnqueued, sumDequeued);
}

void fillQueue(PQHeap& pq, int n) {
    pq.clear(); // start with empty queue
    for (int i = 0; i < n; i++) {
        pq.enqueue({ "", randomReal(0, 10) });
    }
}

void emptyQueue(PQHeap& pq, int n) {
    for (int i = 0; i < n; i++) {
        pq.dequeue();
    }
}

STUDENT_TEST("PQHeap timing test, fillQueue and emptyQueue") {
    PQHeap pq;
    int n = 20000;

    TIME_OPERATION(n, fillQueue(pq, n));
    TIME_OPERATION(n, emptyQueue(pq, n));
}



/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("PQHeap example from writeup, validate each step") {
    PQHeap pq;
    Vector<DataPoint> input = {
        { "R", 4 }, { "A", 5 }, { "B", 3 }, { "K", 7 }, { "G", 2 },
        { "V", 9 }, { "T", 1 }, { "O", 8 }, { "S", 6 } };

    pq.validateInternalState();
    for (DataPoint dp : input) {
        pq.enqueue(dp);
        pq.validateInternalState();
    }
    while (!pq.isEmpty()) {
        pq.dequeue();
        pq.validateInternalState();
    }
}

