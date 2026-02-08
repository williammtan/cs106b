/*
 * Author: William Tan
 * Date: October 16, 2025
 * Description: Use recursion to implement an efficient merge sort algorithm, and expanding on a large vector of sorted queues
 */
#include <iostream>    // for cout, endl
#include "queue.h"
#include "SimpleTest.h"
using namespace std;

// Binary merge iterative implementation, also checks that a&b are sorted if not throws error()
Queue<int> binaryMerge(Queue<int> a, Queue<int> b) {
    Queue<int> result;
    int lastA = INT_MIN;
    int lastB = INT_MIN;
    while(a.size() > 0 || b.size() > 0) {
        // TODO: take care of case when either array is empty...
        if(a.size() == 0) {
            if(lastB > b.peek()) { error("b is not sorted!"); }
            lastB = b.peek();
            result.enqueue(b.dequeue());
        } else if(b.size() == 0) {
            if(lastA > a.peek()) { error("a is not sorted!"); }
            lastA = a.peek();
            result.enqueue(a.dequeue());
        } else if(a.peek() > b.peek()) {
            if(lastB > b.peek()) { error("b is not sorted!"); }
            lastB = b.peek();
            result.enqueue(b.dequeue());
        } else {
            if(lastA > a.peek()) { error("a is not sorted!"); }
            lastA = a.peek();
            result.enqueue(a.dequeue());
        }
    }
    return result;
}

/*
 * The function naiveMultiMerge assumes you have a correctly working
 * binaryMerge function, which this function calls to iteratively
 * merge a collection of sequences, starting off with an empty sequence
 * and repeatedly merging in an additional sequence until all are merged.
 * The code below is provided to you is implemented correctly and you
 * should not need to modify it.
 */
Queue<int> naiveMultiMerge(Vector<Queue<int>>& all) {
    Queue<int> result;

    for (Queue<int>& q : all) {
        result = binaryMerge(q, result);
    }
    return result;
}

// Use divide and conquer to optimize naiveMultiMerge
Queue<int> recMultiMerge(Vector<Queue<int>>& all) {
    // Queue<int> result;
    if(all.size() == 1) {
        return all[0];
    } else {
        Vector<Queue<int>> leftQueues = all.subList(0, all.size()/2);
        Vector<Queue<int>> rightQueues = all.subList(all.size()/2);
        return binaryMerge(recMultiMerge(leftQueues), recMultiMerge(rightQueues));
    }
    // return result;
}


/* * * * * * Test Cases * * * * * */

Queue<int> createSequence(int size);
void distribute(Queue<int> input, Vector<Queue<int>>& all);

PROVIDED_TEST("binaryMerge, two short sequences") {
    Queue<int> a = {2, 4, 5};
    Queue<int> b = {1, 3, 3};
    Queue<int> expected = {1, 2, 3, 3, 4, 5};
    EXPECT_EQUAL(binaryMerge(a, b), expected);
    EXPECT_EQUAL(binaryMerge(b, a), expected);
}

PROVIDED_TEST("naiveMultiMerge, small collection of short sequences") {
    Vector<Queue<int>> all = {{3, 6, 9, 9, 100},
                             {1, 5, 9, 9, 12},
                             {5},
                             {},
                             {-5, -5},
                             {3402}
                            };
    Queue<int> expected = {-5, -5, 1, 3, 5, 5, 6, 9, 9, 9, 9, 12, 100, 3402};
    EXPECT_EQUAL(naiveMultiMerge(all), expected);
}

PROVIDED_TEST("recMultiMerge, compare to naiveMultiMerge") {
    int n = 20;
    Queue<int> input = createSequence(n);
    Vector<Queue<int>> all(n);
    distribute(input, all);
    EXPECT_EQUAL(recMultiMerge(all), naiveMultiMerge(all));
}

PROVIDED_TEST("Time binaryMerge operation") {
    int n = 1000000;
    Queue<int> a = createSequence(n);
    Queue<int> b = createSequence(n);
    TIME_OPERATION(a.size() + b.size(), binaryMerge(a, b));
}

PROVIDED_TEST("Time naiveMultiMerge operation") {
    int n = 11000;
    int k = n/10;
    Queue<int> input = createSequence(n);
    Vector<Queue<int>> all(k);
    distribute(input, all);
    TIME_OPERATION(input.size(), naiveMultiMerge(all));
}
PROVIDED_TEST("Time recMultiMerge operation") {
    int n = 90000;
    int k = n/10;
    Queue<int> input = createSequence(n);
    Vector<Queue<int>> all(k);
    distribute(input, all);
    TIME_OPERATION(input.size(), recMultiMerge(all));
}


/* Test helper to fill queue with sorted sequence */
Queue<int> createSequence(int size) {
    Queue<int> q;
    for (int i = 0; i < size; i++) {
        q.enqueue(i);
    }
    return q;
}

/* Test helper to distribute elements of sorted sequence across k sequences,
   k is size of Vector */
void distribute(Queue<int> input, Vector<Queue<int>>& all) {
    while (!input.isEmpty()) {
        all[randomInteger(0, all.size()-1)].enqueue(input.dequeue());
    }
}

STUDENT_TEST("Test unsorted arrays on binaryMerge") {
    Queue<int> a = {2, 4, 5};
    Queue<int> b = {3, 1, 3};
    EXPECT_ERROR(binaryMerge(a, b));
    EXPECT_ERROR(binaryMerge(b, a));
}

STUDENT_TEST("Test Big-O for binaryMerge") {
    int size = 1000000;
    for(int i=0;i<4;i++) {
        Queue<int> a,b;
        for(int j=0;j<size/2;j++) {
            a.enqueue(j*2);
            b.enqueue(j*2+1);
        }
        TIME_OPERATION(size, binaryMerge(a,b));

        size*=2;
    }
}

STUDENT_TEST("Test Big-O for naiveMultiMerge") {
    int n = pow(2,15);
    // int n=128;

    for(int i=0;i<5;i++) {
        int k = 16;
        for(int j=0;j<5;j++) {
            Vector<Queue<int>> input;
            for(int z=0;z<k;z++) {
                Queue<int> q;
                for(int x=0;x<(n/k);x++) {
                    q.enqueue(x*k+z);
                }
                input.add(q);
            }
            TIME_OPERATION("n="+to_string(n)+", k="+to_string(k), naiveMultiMerge(input));

            k *= 2;
        }
        n *= 2;
    }
}

STUDENT_TEST("compare recMultiMerge to naiveMultiMerge") {
    int n = 200;
    Queue<int> input = createSequence(n);
    Vector<Queue<int>> all(n);
    distribute(input, all);
    EXPECT_EQUAL(recMultiMerge(all), naiveMultiMerge(all));
}

STUDENT_TEST("Test Big-O for recMultiMerge") {
    int n = pow(2,18);
    // int n=128;

    for(int i=0;i<5;i++) {
        int k = 16;
        for(int j=0;j<5;j++) {
            Vector<Queue<int>> input;
            for(int z=0;z<k;z++) {
                Queue<int> q;
                for(int x=0;x<(n/k);x++) {
                    q.enqueue(x*k+z);
                }
                input.add(q);
            }
            TIME_OPERATION("n="+to_string(n)+", k="+to_string(k), recMultiMerge(input));

            k *= 2;
        }
        n *= 2;
    }
}
