/*
 * CS106B Section Handout Test Harness: Section 3
 * ----------------------------------------------
 * These problems have been galvanized from years of
 * section handouts that have been worked on by numerous
 * instructors and TA's. Codified by Chase Davis for CS106B
 * Fall 2020.
 *
 * A huge thank you to Keith Schwarz and Julie Zelenski
 * for creating an amazing testing harness!
 */

#include <iostream>
#include "SimpleTest.h"
#include "error.h"
#include "vector.h"
using namespace std;

/*
 * Weights and Balances (Code Writing)
 * --------------------------------------------------------
 * Write a recursive function that determines whether it is
 * possible to measure out the desired target amount with a
 * given set of weights, which is stored in the vector
 * weights.
 */


bool isMeasurableHelper(int target, int sum1, int sum2, Vector<int>& weights) {
    if(weights.size() == 0) {
        if(sum1+target == sum2 || sum2+target == sum1 || target == sum1+sum2) {
            return true;
        } else {
            return false;
        }
    } else {
        bool can = false;
        int weight = weights[0];
        weights.remove(0);
        can = can || isMeasurableHelper(target, sum1+weight, sum2, weights);
        can = can || isMeasurableHelper(target, sum1, sum2+weight, weights);
        can = can || isMeasurableHelper(target, sum1, sum2, weights); // don't use
        weights.insert(0,weight);
        return can;
    }
}

bool isMeasurable(int target, Vector<int>& weights) {
    // TODO: Your code here
    return isMeasurableHelper(target, 0, 0, weights);
}


/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("Provided Test: Simple Positive Example") {
    Vector<int> weights = {1, 3};
    EXPECT(isMeasurable(2, weights));
}

PROVIDED_TEST("Provided Test: Simple Negative Example") {
    Vector<int> weights = {1, 3};
    EXPECT(!isMeasurable(5, weights));
}

PROVIDED_TEST("Provided Test: Complex Positive Example") {
    Vector<int> weights = {1, 3, 7};
    EXPECT(isMeasurable(6, weights));
}
