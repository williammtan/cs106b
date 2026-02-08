/*
 * Author: William Tan
 * Date: October 16, 2025
 * Description: Recursive functions to check if brackets in a string are balanced
 */
#include <iostream>    // for cout, endl
#include <string>      // for string class
#include "recursion.h"
#include "SimpleTest.h"

using namespace std;

const Set<char> operators = {'(', ')', '[', ']', '{', '}'};
const Map<char, char> operatorStartEnd = {{'(', ')'}, {'[', ']'}, {'{', '}'}};

// Cleans str by only keeping operators
string operatorsFrom(string str) {
    if(str.size() == 0) {
        return "";
    } else {
        char c = str[0];
        str.erase(0,1);
        if(operators.contains(c)) {
            return c + operatorsFrom(str);
        }
        return operatorsFrom(str);
    }
}

// Recursively checks if operators are matched by checking if any 2 operators are opened and closed and recursing the rest until the string its empty.
bool operatorsAreMatched(string ops) {
    if(ops.size() == 0) {
        return true;
    } else {
        for(int i=0;i<ops.size()-1;i++) {
            if(operatorStartEnd[ops[i]]==ops[i+1]) {
                // remove and recurse
                ops.erase(i, 2);
                return operatorsAreMatched(ops);
            }
        }
    }
    return false;
}

/*
 * The isBalanced function assumes correct implementation of
 * the above two functions operatorsFrom and operatorsMatch.
 * It uses operatorsFrom to extract the operator characters
 * from the input string and then confirms that those
 * operators are balanced by using operatorsMatch.
 * You should not modify the provided code in the isBalanced
 * function.  If the previous two functions have been implemented
 * correctly, the provided isBalanced will correctly report whether
 * the input string has balanced bracketing operators.
 */
bool isBalanced(string str) {
    string ops = operatorsFrom(str);
    return operatorsAreMatched(ops);
}


/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("operatorsFrom on simple example") {
    EXPECT_EQUAL(operatorsFrom("vec[3]"), "[]");
}

PROVIDED_TEST("operatorsAreMatched on simple example") {
    EXPECT(operatorsAreMatched("{}"));
}

PROVIDED_TEST("isBalanced on example from writeup") {
    string example ="int main() { int x = 2 * (vec[2] + 3); x = (1 + random()); }";
    EXPECT(isBalanced(example));
}

PROVIDED_TEST("isBalanced on non-balanced examples from writeup") {
    EXPECT(!isBalanced("( ( [ a ] )"));
    EXPECT(!isBalanced("3 ) ("));
    EXPECT(!isBalanced("{ ( x } y )"));
}

STUDENT_TEST("operatorsFrom") {
    EXPECT_EQUAL(operatorsFrom("{e{e]"), "{{]");
    EXPECT_EQUAL(operatorsFrom("ee"), "");
}

STUDENT_TEST("operatorsAreMatched") {
    EXPECT_EQUAL(operatorsAreMatched("[(])"), false);
    EXPECT_EQUAL(operatorsAreMatched("[()]"), true);
    EXPECT_EQUAL(operatorsAreMatched("]()]"), false);
    EXPECT_EQUAL(operatorsAreMatched(""), true);
}
