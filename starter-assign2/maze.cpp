#include <iostream>
#include <fstream>
#include "error.h"
#include "filelib.h"
#include "grid.h"
#include "maze.h"
#include "mazegraphics.h"
#include "queue.h"
#include "set.h"
#include "stack.h"
#include "vector.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;


// Generate valid moves from N, E, S, W directions, excluding walls
Set<GridLocation> generateValidMoves(Grid<bool>& maze, GridLocation cur) {
    Set<GridLocation> neighbors;

    Vector<GridLocation> dgs = {GridLocation(1,0), GridLocation(-1,0), GridLocation(0,1), GridLocation(0,-1)};
    for(GridLocation dg: dgs) {
        // check
        int r = cur.row+dg.row;
        int c = cur.col+dg.col;
        GridLocation moveLoc = GridLocation(r,c);
        if(r <= maze.numRows()-1 && r >= 0 && c <= maze.numCols()-1 && c >= 0 && maze[moveLoc]) {
            neighbors.add(moveLoc);
        }
    }

    return neighbors;
}

// Validate a path through the maze, ensuring it starts at entry, ends at exit, moves sequentially, and does not form a loop
void validatePath(Grid<bool>& maze, Vector<GridLocation>& path) {
    if (path.isEmpty()) {
        error("Path is empty!");
    }

    if (path[0] != GridLocation(0,0)) {
        error("Path doesn't start at entry!");
    }

    if (path[path.size()-1] != GridLocation(maze.numRows()-1, maze.numCols()-1)) {
        error("Path doesn't end at exit!");
    }

    for(int i=1;i<path.size();i++) {
        // check that move from i-1 to i is OK
        Set<GridLocation> validMoves = generateValidMoves(maze, path[i-1]);
        if(!validMoves.contains(path[i])) {
            error("Some path is not a valid move!");
        }
    }

    Set<GridLocation> pathSet;
    for(GridLocation gl: path) {
        pathSet.add(gl);
    }

    if(path.size() != pathSet.size()) {
        error("Path contains a loop!");
    }
}

// Solve maze using BFS algorithm using the Queue
Vector<GridLocation> solveMazeBFS(Grid<bool>& maze) {
    Vector<GridLocation> path;
    Queue<Vector<GridLocation>> allPaths;
    Set<GridLocation> searched;

    drawMaze(maze);

    searched.add(GridLocation(0,0));
    allPaths.enqueue({GridLocation(0,0)});
    while(!allPaths.isEmpty()) {
        Vector<GridLocation> currentPath = allPaths.dequeue();
        highlightPath(currentPath, "green", 10);
        GridLocation lastLoc = currentPath[currentPath.size()-1];
        searched.add(lastLoc);

        if(lastLoc == GridLocation(maze.numRows()-1, maze.numCols()-1)) {
            path = currentPath;
            break;
        }
        Set<GridLocation> possibleMoves = generateValidMoves(maze, lastLoc);
        for(GridLocation gl: possibleMoves) {
            if(!searched.contains(gl)) {
                currentPath.add(gl);
                allPaths.enqueue(currentPath);
                currentPath.remove(currentPath.size()-1);
            }
        }
    }
    return path;
}

// Solve maze using DFS algorithm using the Stack
Vector<GridLocation> solveMazeDFS(Grid<bool>& maze) {
    Vector<GridLocation> path;
    Stack<Vector<GridLocation>> allPaths;
    Set<GridLocation> searched;

    drawMaze(maze);

    searched.add(GridLocation(0,0));
    allPaths.push({GridLocation(0,0)});
    while(!allPaths.isEmpty()) {
        Vector<GridLocation> currentPath = allPaths.pop();
        highlightPath(currentPath, "green", 10);
        GridLocation lastLoc = currentPath[currentPath.size()-1];
        searched.add(lastLoc);

        if(lastLoc == GridLocation(maze.numRows()-1, maze.numCols()-1)) {
            path = currentPath;
            break;
        }
        Set<GridLocation> possibleMoves = generateValidMoves(maze, lastLoc);
        for(GridLocation gl: possibleMoves) {
            if(!searched.contains(gl)) {
                currentPath.add(gl);
                allPaths.push(currentPath);
                currentPath.remove(currentPath.size()-1);
            }
        }
    }


    return path;
}

/*
 * The given readMazeFile function correctly reads a well-formed
 * maze from a file.
 *
 * This provided function is fully correct. You do not need to change
 * any of the code in this function.
 */
void readMazeFile(string filename, Grid<bool>& maze) {
    /* The following code reads data from the file into a Vector
     * of strings representing the lines of the file.
     */
    ifstream in;

    if (!openFile(in, filename))
        error("Cannot open file named " + filename);

    Vector<string> lines = stringSplit(readEntire(in), '\n');

    /* Now that the file data has been read into the Vector, populate
     * the maze grid.
     */
    int numRows = lines.size();        // rows is count of lines
    int numCols = lines[0].length();   // cols is length of line
    maze.resize(numRows, numCols);     // resize grid dimensions

    for (int r = 0; r < numRows; r++) {
        if (lines[r].length() != numCols) {
            error("Maze row has inconsistent number of columns");
        }
        for (int c = 0; c < numCols; c++) {
            char ch = lines[r][c];
            if (ch == '@') {        // wall
                maze[r][c] = false;
            } else if (ch == '-') { // corridor
                maze[r][c] = true;
            } else {
                error("Maze location has invalid character: '" + charToString(ch) + "'");
            }
        }
    }
}

/* The given readSolutionFile correctly reads a path from a file.
 *
 * This provided function is fully correct. You do not need to change
 * any of the code in this function.
 */
void readSolutionFile(string filename, Vector<GridLocation>& soln) {
    ifstream in;

    if (!openFile(in, filename)) {
        error("Cannot open file named " + filename);
    }

    if (!(in >> soln)) {// if not successfully read
        error("Maze solution did not have the correct format.");
    }
}


/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("generateValidMoves on location in the center of 3x3 grid with no walls") {
    Grid<bool> maze = {{true, true, true},
                       {true, true, true},
                       {true, true, true}};
    GridLocation center = {1, 1};
    Set<GridLocation> expected = {{0, 1}, {1, 0}, {1, 2}, {2, 1}};

    EXPECT_EQUAL(generateValidMoves(maze, center), expected);
}

PROVIDED_TEST("generateValidMoves on location on the side of 3x3 grid with no walls") {
    Grid<bool> maze = {{true, true, true},
                       {true, true, true},
                       {true, true, true}};
    GridLocation side = {0, 1};
    Set<GridLocation> expected = {{0, 0}, {0, 2}, {1, 1}};

    EXPECT_EQUAL(generateValidMoves(maze, side), expected);
}

PROVIDED_TEST("generateValidMoves on corner of 2x2 grid with walls") {
    Grid<bool> maze = {{true, false},
                       {true, true}};
    GridLocation corner = {0, 0};
    Set<GridLocation> expected = {{1, 0}};

    EXPECT_EQUAL(generateValidMoves(maze, corner), expected);
}

PROVIDED_TEST("validatePath on correct solution, hand-constructed maze") {
    Grid<bool> maze = {{true, false},
                       {true, true}};
    Vector<GridLocation> soln = { {0 ,0}, {1, 0}, {1, 1} };

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

PROVIDED_TEST("validatePath on correct solution read from file, medium maze") {
    Grid<bool> maze;
    Vector<GridLocation> soln;
    readMazeFile("res/5x7.maze", maze);
    readSolutionFile("res/5x7.soln", soln);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

PROVIDED_TEST("validatePath on invalid path should raise error") {
    Grid<bool> maze = {{true, false},
                       {true, true},
                       {true, true}};
    Vector<GridLocation> notBeginAtEntry = { {1, 1}, {2, 1} };
    Vector<GridLocation> notEndAtExit = { {0, 0}, {1, 0}, {2, 0} };
    Vector<GridLocation> moveThroughWall = { {0 ,0}, {0, 1}, {1, 1}, {2, 1} };

    EXPECT_ERROR(validatePath(maze, notBeginAtEntry));
    EXPECT_ERROR(validatePath(maze, notEndAtExit));
    EXPECT_ERROR(validatePath(maze, moveThroughWall));
}

PROVIDED_TEST("solveMazeBFS on file 5x7") {
    Grid<bool> maze;
    readMazeFile("res/5x7.maze", maze);
    Vector<GridLocation> soln = solveMazeBFS(maze);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

PROVIDED_TEST("solveMazeDFS on file 21x23") {
    Grid<bool> maze;
    readMazeFile("res/21x23.maze", maze);
    Vector<GridLocation> soln = solveMazeDFS(maze);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

// TODO: add your test cases here
STUDENT_TEST("generateValidMoves on location in the corner of 3x3 grid with no walls") {
    Grid<bool> maze = {{true, true, true},
                       {true, true, true},
                       {true, true, true}};
    GridLocation corner = {0, 0};
    Set<GridLocation> expected = {{0, 1}, {1, 0}};

    EXPECT_EQUAL(generateValidMoves(maze, corner), expected);
}

STUDENT_TEST("generateValidMoves on location in the side corner of 3x3 grid with walls") {
    Grid<bool> maze = {{false, true, true},
                       {true, true, true},
                       {true, true, true}};
    GridLocation sideCorner= {1, 0};
    Set<GridLocation> expected = {{2,0}, {1,1}};

    EXPECT_EQUAL(generateValidMoves(maze, sideCorner), expected);
}


STUDENT_TEST("generateValidMoves on location in the side corner of 3x3 grid fully boxed up with walls") {
    Grid<bool> maze = {{false, true, true},
                       {true, false, true},
                       {false, true, true}};
    GridLocation sideCorner= {1, 0};
    Set<GridLocation> expected = {};

    EXPECT_EQUAL(generateValidMoves(maze, sideCorner), expected);
}



STUDENT_TEST("validatePath on invalid looped path") {
    Grid<bool> maze = {{true, false, true},
                       {true, true, true},
                       {true, true, true}};
    Vector<GridLocation> loop = {{0, 0}, {1, 0}, {2,0}, {2,1}, {1,1}, {1,0}, {1,1}, {1,2}, {2,2}};

    EXPECT_ERROR(validatePath(maze, loop));
}

STUDENT_TEST("validatePath on valid complex path") {
    Grid<bool> maze = {{true, false, true},
                       {true, true, true},
                       {true, true, true}};
    Vector<GridLocation> ok = {{0, 0}, {1, 0}, {2,0}, {2,1}, {1,1}, {1,2}, {2,2}};

    EXPECT_NO_ERROR(validatePath(maze, ok));
}


STUDENT_TEST("validatePath on invalid path containing a gap") {
    Grid<bool> maze = {{true, false, true},
                       {true, true, true},
                       {true, true, true}};
    Vector<GridLocation> gap = {{0, 0}, {1, 0}, {2,1}, {1,1}, {1,2}, {2,2}};

    EXPECT_ERROR(validatePath(maze, gap));
}


STUDENT_TEST("solveMazeBFS on file 21x23") {
    Grid<bool> maze;
    readMazeFile("res/21x23.maze", maze);
    Vector<GridLocation> soln = solveMazeBFS(maze);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

STUDENT_TEST("solveMazeBFS on file 25x15") {
    Grid<bool> maze;
    readMazeFile("res/25x15.maze", maze);
    Vector<GridLocation> soln = solveMazeBFS(maze);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}


STUDENT_TEST("solveMazeDFS on file 21x23") {
    Grid<bool> maze;
    readMazeFile("res/21x23.maze", maze);
    Vector<GridLocation> soln = solveMazeDFS(maze);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

STUDENT_TEST("solveMazeDFS on file 25x15") {
    Grid<bool> maze;
    readMazeFile("res/25x15.maze", maze);
    Vector<GridLocation> soln = solveMazeDFS(maze);

    EXPECT_NO_ERROR(validatePath(maze, soln));
}

