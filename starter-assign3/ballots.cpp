/*
 * Author: William Tan
 * Date: October 16, 2025
 * Description: Perform recursive functions to find orderings of a "good" ballot.
 */
#include "recursion.h"
#include "SimpleTest.h"
using namespace std;

// Count all orderings/permutations of a As and b Bs
int countAllOrderings(int a, int b) {
    int sum = 0;
    if(a==0&&b==0) {return 1;}
    if(a > 0) {
        sum += countAllOrderings(a-1,b);
    }
    if(b > 0) {
        sum += countAllOrderings(a,b-1);
    }
    return sum;
}

// Use similar logic as countAllOrderings but prune search when aa <= 0
int countGoodOrderingsRecurse(int a, int b, int aa) {
    int sum = 0;
    if(a==0&&b==0) {return 1;}
    if(a > 0 && aa > 0) {
        sum += countGoodOrderingsRecurse(a-1,b,aa+1);
    }
    if(b > 0 && aa > 1) {
        sum += countGoodOrderingsRecurse(a,b-1,aa-1);
    }
    return sum;
}


// Count the number of "good orderings" by calling countGoodOrderingsRecurse
int countGoodOrderings(int a, int b) {
    if(a > 0) {
        return countGoodOrderingsRecurse(a-1, b, 1);
    } else {
        return 0;
    }
}

/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("countAllOrderings, two A one B") {
   EXPECT_EQUAL(countAllOrderings(2, 1), 3);
}

PROVIDED_TEST("countGoodOrderings, two A one B") {
   EXPECT_EQUAL(countGoodOrderings(2, 1), 1);
}

STUDENT_TEST("countAllOrderings") {
    EXPECT_EQUAL(countAllOrderings(6,0), 1); // AAAAAA
    EXPECT_EQUAL(countAllOrderings(2,2), 6); // AABB, ABAB, ABBA, BBAA, BABA, BAAB
}

STUDENT_TEST("countGoodOrderings") {
    EXPECT_EQUAL(countGoodOrderings(6,0), 1); // AAAAAA
    EXPECT_EQUAL(countGoodOrderings(0,6), 0); // BBBBBB
    EXPECT_EQUAL(countGoodOrderings(2,1), 1); // AAB
    EXPECT_EQUAL(countGoodOrderings(1,2), 0); // NONE
    EXPECT_EQUAL(countGoodOrderings(3,1), 2); // AABA AAAB
}

STUDENT_TEST("countGoodOrderings with Bertrand's Theorem") {
    for(int b=1;b<=15;b++) {
        for(int a=b+1;a<=15;a++) {
            double algoRatio = double(countGoodOrderings(a,b)) / countAllOrderings(a,b);
            double mathRatio = double(a-b)/(a+b);
            EXPECT_EQUAL(algoRatio, mathRatio);
        }
    }
}
