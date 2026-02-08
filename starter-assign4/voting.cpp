/*
 * Author: William Tan
 * Date: October 16, 2025
 * Description: Use recursive backtracking to implement a search for the proportion of critical votes by each participating block
 */
#include <iostream>    // for cout, endl
#include <string>      // for string class
#include "voting.h"
#include "SimpleTest.h"
using namespace std;

// Returns the sum of a vector of ints
int vectorSum(Vector<int>& lst) {
    int sum=0;
    for(int x: lst) {
        sum += x;
    }
    return sum;
}

// Recursive backtracking function to search through all possible coalitions, keep track of the voteNet (the net vote count difference), and returns the number of critical votes are found
int computeCriticalVotes(int votes, Vector<int>& otherBlocks, int voteNet) {
    if(otherBlocks.size() == 0) {
        return (voteNet-votes <= 0 && voteNet+votes > 0);
    }

    int numCriticalVotes = 0;

    int lastVote = otherBlocks[otherBlocks.size()-1];
    otherBlocks.remove(otherBlocks.size()-1);
    numCriticalVotes += computeCriticalVotes(votes, otherBlocks, voteNet+lastVote);
    numCriticalVotes += computeCriticalVotes(votes, otherBlocks, voteNet-lastVote);
    otherBlocks.add(lastVote);
    return numCriticalVotes;
}

 // Computes the percentage of critical votes of each participating block given the number of votes per block
Vector<int> computePowerIndexes(Vector<int>& blocks) {
    Vector<int> criticalVoteCounts, result;

    for(int i=0;i<blocks.size();i++) {
        int votes = blocks[i];
        blocks.remove(i);
        criticalVoteCounts.add(computeCriticalVotes(votes, blocks, 0));
        blocks.insert(i, votes);
    }

    int totalCriticalVotes = vectorSum(criticalVoteCounts);
    for(int voteCounts: criticalVoteCounts) {
        result.add(voteCounts*100/totalCriticalVotes);
    }
    return result;
}

/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("Test power index, blocks 50-49-1") {
    Vector<int> blocks = {50, 49, 1};
    Vector<int> expected = {60, 20, 20};
    EXPECT_EQUAL(computePowerIndexes(blocks), expected);
}

PROVIDED_TEST("Test power index, blocks Hempshead 1-1-3-7-9-9") {
    Vector<int> blocks = {1, 1, 3, 7, 9, 9};
    Vector<int> expected = {0, 0, 0, 33, 33, 33};
    EXPECT_EQUAL(computePowerIndexes(blocks), expected);
}

PROVIDED_TEST("Test power index, blocks CA-TX-NY 55-38-39") {
    Vector<int> blocks = {55, 38, 29};
    Vector<int> expected = {33, 33, 33};
    EXPECT_EQUAL(computePowerIndexes(blocks), expected);
}

PROVIDED_TEST("Test power index, blocks CA-TX-GA 55-38-16") {
    Vector<int> blocks = {55, 38, 16};
    Vector<int> expected = {100, 0, 0};
    EXPECT_EQUAL(computePowerIndexes(blocks), expected);
}

PROVIDED_TEST("Test power index, blocks EU post-Nice") {
    // Estonia is one of those 4s!!
    Vector<int> blocks = {29,29,29,29,27,27,14,13,12,12,12,12,12,10,10,10,7,7,7,7,7,4,4,4,4,4,3};
    Vector<int> expected = {8, 8, 8, 8, 7, 7, 3, 3, 3, 3, 3, 3, 3, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0};
    EXPECT_EQUAL(computePowerIndexes(blocks), expected);
}

PROVIDED_TEST("Time power index operation") {
    Vector<int> blocks;
    for (int i = 0; i < 15; i++) {
        blocks.add(randomInteger(1, 10));
    }
    TIME_OPERATION(blocks.size(), computePowerIndexes(blocks));
}

STUDENT_TEST("Time computePowerIndexes over 20 cases") {
    Vector<int> blocks;
    TIME_OPERATION(blocks.size(), computePowerIndexes(blocks));
    for(int i=0;i<20;i++) {
        blocks.add(randomInteger(1, 10));
        TIME_OPERATION(blocks.size(), computePowerIndexes(blocks));
    }
}

