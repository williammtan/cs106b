/*
 * Author: William Tan
 * Date: October 16, 2025
 * Description: Recursive functions to draw a sierpinski triangle
 */
#include <iostream>    // for cout, endl
#include "recursion.h"
#include "SimpleTest.h"
using namespace std;

/*
 * This function draws a filled, black triangle on the provided GWindow
 * that is defined by the corner GPoints one, two, and three. This
 * function has been provided for you and does not need to be modified.
 */
void fillBlackTriangle(GWindow& window, GPoint one, GPoint two, GPoint three) {
    window.setColor("black");
    window.fillPolygon( {one, two, three} );
}

// Draws the Sierpinski triangle by recursively calling fillBlackTriangle
int drawSierpinskiTriangle(GWindow& window, GPoint one, GPoint two, GPoint three, int order) {
    if(order == 0) {
        fillBlackTriangle(window, one, two, three);
        return 1;
    } else {
        GPoint midLeft = GPoint((one.x+two.x)/2, (one.y+two.y)/2);
        GPoint midRight = GPoint((two.x+three.x)/2, (two.y+three.y)/2);
        GPoint midBottom = GPoint((one.x+three.x)/2, (one.y+three.y)/2);

        int val = drawSierpinskiTriangle(window, one, midLeft, midBottom, order-1);
        drawSierpinskiTriangle(window, midLeft, two, midRight, order-1);
        drawSierpinskiTriangle(window, midBottom, midRight, three, order-1);
        return val*3;
    }
}


/* * * * * * Test Cases * * * * * */

/*
 * Do not modify the code beyond this line! There are no
 * unit tests for this problem. You should do all your testing
 * via the interactive demo.
 */

PROVIDED_TEST("Test fractal drawing interactively using graphical demo") {
    runInteractiveDemo();
}

