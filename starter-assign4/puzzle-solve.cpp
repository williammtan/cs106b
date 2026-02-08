/*
 * Author: William Tan
 * Date: October 16, 2025
 * Description: Use recursive backtracking to solve a puzzle matching game
 */
#include "puzzle-solve.h"
#include "Puzzle.h"
#include "PuzzleGUI.h"
#include "SimpleTest.h"
#include "gwindow.h"

using namespace std;

void tileMatch() {
    Puzzle puzzle;
    Vector<Tile> tiles;
    Action action;

    loadPuzzleConfig("puzzles/turtles/turtles.txt", puzzle, tiles);
    // loadPuzzleConfig("puzzles/cola/cola.txt", puzzle, tiles);
    updateDisplay(puzzle, tiles);

    do {
        action = playInteractive(puzzle, tiles);
        if (action == LOAD_NEW) {
            string configFile = chooseFileDialog();
            loadPuzzleConfig(configFile, puzzle, tiles);
            updateDisplay(puzzle, tiles);
        } else if (action == RUN_SOLVE) {
            bool success = solve(puzzle, tiles);
            cout << "Found solution to puzzle? " << boolalpha << success << endl;
            updateDisplay(puzzle, tiles);
        }
    } while (action != QUIT);
}

bool solve(Puzzle& puzzle, Vector<Tile>& tileVec) {
    // base case: solved or deadend
    if(puzzle.isFull()) {
        return true;
    }

    bool solved = false;


    // STRATEGY: find all possible tiles, and check all directions
    // for each, add then recurse then remove


    for(int i=0;i<tileVec.size();i++) {
        Tile tile = tileVec[i];
        if(solved) {
            // prune if already solved
            break;
        }
        for(int j=0;j<4;j++) {
            tile.rotate();
            if(puzzle.canAdd(tile)) {
                puzzle.add(tile);
                tileVec.remove(i);
                updateDisplay(puzzle, tileVec);
                // pause(50);

                // recurse
                solved = solve(puzzle, tileVec);
                if(solved) {
                    // don't backtrack if solved

                    break;
                }

                // backtrack
                puzzle.remove();
                tileVec.insert(i, tile);
                updateDisplay(puzzle, tileVec);
                // pause(50);
            }
        }
    }

    return solved;
}
