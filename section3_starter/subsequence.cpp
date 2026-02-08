/*
 * CS106B Section Handout Test Harness: Section 2
 * ----------------------------------------------
 * These problems have been galvanized from years of
 * section handouts that have been worked on by numerous
 * instructors and TA's. Codified by Trip Master and Nick
 * Bowman for CS106B.
 *
 * A huge thank you to Keith Schwarz and Julie Zelenski
 * for creating an amazing testing harness!
 */

#include <iostream>
#include "SimpleTest.h"
#include "error.h"
using namespace std;

/*
 * isSubsequence (Code Writing)
 * --------------------------------------------------------
 * Write a recursive function named isSubsequence that takes
 * two strings and returns true if the second string is a
 * subsequence of the first string. A string is a subsequence
 * of another if it contains the same letters in the same order,
 * but not necessarily consecutively. You can assume both
 * strings are already lower-cased.
 */

bool isSubsequence(string big, string small) {
    if(big == small) {return true;}

    if(big.size() == 0) {
        return false;
    } else {
        for(int i=0;i<big.size();i++) {
            char taken = big[i];
            big.erase(i, 1);
            if(isSubsequence(big, small)) return true;
            big.insert(i, 1, taken);
        }
    }
    return false;
}


/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("Provided Test: Examples from handout.") {
    EXPECT_EQUAL(isSubsequence("computer", "core"), false);
    EXPECT_EQUAL(isSubsequence("computer", "cope"), true);
    EXPECT_EQUAL(isSubsequence("computer", "computer"), true);
}


