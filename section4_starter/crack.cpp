/*
 * CS106B Section Handout Test Harness: Section 2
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
using namespace std;

/*
 * Cracking Passwords (Code Writing)
 * --------------------------------------------------------
 * Write a function crack that takes in the maximum length a
 * site allows for a user's password and tries to find the
 * password into an account by using recursive backtracking to
 * attempt all possible passwords up to that length (inclusive).
 */

bool login(string password) {
    return (password == "csb");
}

void crackHelper(string& password, int n, string& solved) {
    if (login(password)) {
        solved = password;
        return;
    }
    if(n == 0) {
        return;
    } else {
        for(int i=0;i<24;i++) {
            char c = 'a' + i;
            password += c;
            crackHelper(password, n-1, solved);
            password.erase(password.size()-1);
        }
        for(int i=0;i<24;i++) {
            char c = 'A' + i;
            password += c;
            crackHelper(password, n-1, solved);
            password.erase(password.size()-1);
        }
    }
}

string crackingPasswords(int n) {
    string solved = "";
    string password = "";
    crackHelper(password, n, solved);
    return solved;
}


/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("Provided Test: Example from handout.") {
    EXPECT_EQUAL(crackingPasswords(3), "csb");
}
