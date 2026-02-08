/*
 * TODO: remove and replace this file header comment
 * This is a .cpp file you will edit and turn in.
 * Remove starter comments and add your own
 * comments on each function and on complex code sections.
 */
#include "console.h"
#include <iostream>
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

/* The divisorSum function takes one argument `n` and calculates the
 * sum of proper divisors of `n` excluding itself. To find divisors
 * a loop iterates over all numbers from 1 to n-1, testing for a
 * zero remainder from the division using the modulus operator %
 *
 * Note: the C++ long type is a variant of int that allows for a
 * larger range of values. For all intents and purposes, you can
 * treat it like you would an int.
 */
long divisorSum(long n) {
    long total = 0;
    for (long divisor = 1; divisor < n; divisor++) {
        if (n % divisor == 0) {
            total += divisor;
        }
    }
    return total;
}

/* The isPerfect function takes one argument `n` and returns a boolean
 * (true/false) value indicating whether or not `n` is perfect.
 * A perfect number is a non-zero positive number whose sum
 * of its proper divisors is equal to itself.
 */
bool isPerfect(long n) {
    return (n != 0) && (n == divisorSum(n));
}

/* The findPerfects function takes one argument `stop` and performs
 * an exhaustive search for perfect numbers over the range 1 to `stop`.
 * Each perfect number found is printed to the console.
 */
void findPerfects(long stop) {
    for (long num = 1; num < stop; num++) {
        if (isPerfect(num)) {
            cout << "Found perfect number: " << num << endl;
        }
        if (num % 10000 == 0) cout << "." << flush; // progress bar
    }
    cout << endl << "Done searching up to " << stop << endl;
}

long smarterSum(long n) {
    // Faster implementation of divisorSum, searching only up to sqrt(n) and also selecting the conjugate product of a divisor
    long total = 1; // we skip 1 because 1 is always a divisor and we should ignore the conjugate product n in the sum
    for(long d=2; d <= sqrt(n); d++) {
        if(n % d == 0) {
            long other = n/d;
            total += d;
            if(other != d) {
                total += other;
            }
        }
    }
    return total;
}

bool isPerfectSmarter(long n) {
    // Check if number is a perfect sum
    return (n!=0) && (n == smarterSum(n));
}

void findPerfectsSmarter(long stop) {
    // Faster implementation of findPerfects, using isPerfectSmarter
    for (long num = 1; num < stop; num++) {
        if (isPerfectSmarter(num)) {
            cout << "Found perfect number: " << num << endl;
        }
        if (num % 10000 == 0) cout << "." << flush; // progress bar
    }
    cout << endl << "Done searching up to " << stop << endl;
}

long findNthPerfectEuclid(long n) {
    // Use Euclid's method to find the Nth perfect number
    long k=1;
    long x=0;
    long pn=6;
    while(x<n) {
        long m = pow(2, k)-1;
        if(smarterSum(m) == 1 && m > 1) {
            // prime
            pn = pow(2,k-1)*(pow(2,k)-1);
            x++;
        }
        k++;
    }
    return pn;
}


/* * * * * * Test Cases * * * * * */

/* Note: Do not add or remove any of the PROVIDED_TEST tests.
 * You should add your own STUDENT_TEST tests below the
 * provided tests.
 */

PROVIDED_TEST("Confirm divisorSum of small inputs") {
    EXPECT_EQUAL(divisorSum(1), 0);
    EXPECT_EQUAL(divisorSum(6), 6);
    EXPECT_EQUAL(divisorSum(12), 16);
}

PROVIDED_TEST("Confirm 6 and 28 are perfect") {
    EXPECT(isPerfect(6));
    EXPECT(isPerfect(28));
}

PROVIDED_TEST("Confirm 12 and 98765 are not perfect") {
    EXPECT(!isPerfect(12));
    EXPECT(!isPerfect(98765));
}

PROVIDED_TEST("Test oddballs: 0 and 1 are not perfect") {
    EXPECT(!isPerfect(0));
    EXPECT(!isPerfect(1));
}

PROVIDED_TEST("Confirm 33550336 is perfect") {
    EXPECT(isPerfect(33550336));
}

PROVIDED_TEST("Time trial of findPerfects on input size 1000") {
    TIME_OPERATION(1000, findPerfects(1000));
}

// TODO: add your student test cases here


STUDENT_TEST("Test max size in 60s") {
    TIME_OPERATION(41250, findPerfects(41250));
    TIME_OPERATION(82500, findPerfects(82500));
    TIME_OPERATION(165000, findPerfects(165000));
    TIME_OPERATION(330000, findPerfects(330000));
}

STUDENT_TEST("Test isPerfect for negative numbers") {
    EXPECT(!isPerfect(-1));
    EXPECT(!isPerfect(-100));
    EXPECT(!isPerfect(-10000));
}

STUDENT_TEST("Test isPerfectSmarter") {
    EXPECT_EQUAL(smarterSum(24), 36); // 1, 2, 3, 4, 6, 8, 12 = 36
    EXPECT_EQUAL(smarterSum(25), 6); // 1, 5
    EXPECT_EQUAL(smarterSum(26), 16); // 1, 2, 13 = 16
    EXPECT_EQUAL(smarterSum(6), 6);
    EXPECT_EQUAL(smarterSum(28), 28);

}

STUDENT_TEST("Test max size in 60s") {
    TIME_OPERATION(10000000, findPerfectsSmarter(10000000));
    TIME_OPERATION(5000000, findPerfectsSmarter(5000000));
    TIME_OPERATION(2500000, findPerfectsSmarter(2500000));
    TIME_OPERATION(1250000, findPerfectsSmarter(1250000));
}

STUDENT_TEST("Euclid Test") {
    EXPECT(isPerfect(findNthPerfectEuclid(1)));
    EXPECT(isPerfect(findNthPerfectEuclid(2)));
    EXPECT(isPerfect(findNthPerfectEuclid(3)));
    EXPECT(isPerfect(findNthPerfectEuclid(4)));
    EXPECT(isPerfect(findNthPerfectEuclid(5)));
}


/*
 * Below is a suggestion of how to use a loop to set the input sizes
 * for a sequence of time trials.
 *
 *
STUDENT_TEST("Multiple time trials of findPerfects on increasing input sizes") {

    int smallest = 1000, largest = 8000;

    for (int size = smallest; size <= largest; size *= 2) {
        TIME_OPERATION(size, findPerfects(size));
    }
}

*/
