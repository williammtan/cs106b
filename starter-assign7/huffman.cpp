#include "bits.h"
#include "treenode.h"
#include "huffman.h"
#include "map.h"
#include "vector.h"
#include "priorityqueue.h"
#include "strlib.h"
#include "SimpleTest.h"  // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

/**
 * Given a Queue<Bit> containing the compressed message bits and the encoding tree
 * used to encode those bits, decode the bits back to the original message text.
 *
 * You can assume that tree is a well-formed non-empty encoding tree and
 * messageBits queue contains a valid sequence of encoded bits.
 *
 * Your implementation may change the messageBits queue however you like. There
 * are no requirements about what it should look like after this function
 * returns. The encoding tree should be unchanged.
 *
 * This function will iteratively take bits from messageBits, and moving a pointer until
 * it reaches a leaf. Once it reaches a leaf, it will add the character [ch] to the output
 * string.
 */
string decodeText(EncodingTreeNode* tree, Queue<Bit>& messageBits) {
    string s = "";
    EncodingTreeNode* ptr = tree;
    while(!messageBits.isEmpty()) {
        Bit b = messageBits.dequeue();
        if(b == 0) {
            ptr = ptr->zero;
        } else {
            ptr = ptr->one;
        }

        if(ptr->isLeaf()) {
            s += ptr->ch;
            ptr = tree;
        }
    }
    return s;
}


void unflattenTreeHelper(EncodingTreeNode* ptr, Queue<Bit>& treeShape, Queue<char>& treeLeaves) {
    if(treeShape.isEmpty()) {
        return;
    }

    Bit b = treeShape.dequeue();
    if(b == 0) {
        ptr->ch = treeLeaves.dequeue();
    } else {
        EncodingTreeNode* leftNode = new EncodingTreeNode(nullptr, nullptr);
        EncodingTreeNode* rightNode = new EncodingTreeNode(nullptr, nullptr);
        ptr->zero = leftNode;
        ptr->one = rightNode;
        unflattenTreeHelper(leftNode, treeShape, treeLeaves);
        unflattenTreeHelper(rightNode, treeShape, treeLeaves);
    }
}

/**
 * Reconstruct encoding tree from flattened form Queue<Bit> and Queue<char>.
 *
 * You can assume that the queues are well-formed and represent
 * a valid encoding tree.
 *
 * Your implementation may change the queue parameters however you like. There
 * are no requirements about what they should look like after this function
 * returns.
 *
 * Call helper method to recursively fill the tree.
 */
EncodingTreeNode* unflattenTree(Queue<Bit>& treeShape, Queue<char>& treeLeaves) {
    EncodingTreeNode* parent = new EncodingTreeNode(nullptr, nullptr);;
    unflattenTreeHelper(parent, treeShape, treeLeaves);

    return parent;
}

/**
 * Decompress the given EncodedData and return the original text.
 *
 * You can assume the input data is well-formed and was created by a correct
 * implementation of compress.
 *
 * Your implementation may change the data parameter however you like. There
 * are no requirements about what it should look like after this function
 * returns.
 *
 * Builds the tree with unflattenTree and returns decodeText().
 */
string decompress(EncodedData& data) {
    EncodingTreeNode* tree = unflattenTree(data.treeShape, data.treeLeaves);
    string decodedText = decodeText(tree, data.messageBits);
    deallocateTree(tree);          // free all nodes
    return decodedText;
}

Map<char, int> createCountsTable(string text) {
    Map<char, int> m;
    for(char c: text) {
        m[c]++;
    }
    return m;
}

/**
 * Constructs an optimal Huffman coding tree for the given text, using
 * the algorithm described in lecture.
 *
 * Reports an error if the input text does not contain at least
 * two distinct characters.
 *
 * When assembling larger trees out of smaller ones, make sure to set the first
 * tree dequeued from the queue to be the zero subtree of the new tree and the
 * second tree as the one subtree.
 *
 * Builds a table of character counts and indexes this in the priority queue.
 * Then iteratively merges the smallest trees in the priority queue until one
 * tree is left. Returns this final tree.
 */
EncodingTreeNode* buildHuffmanTree(string text) {
    Map<char, int> countsTable = createCountsTable(text);
    PriorityQueue<EncodingTreeNode*> pq;

    if(countsTable.size() < 2) {
        throw invalid_argument("Text doesn't not contain at least two distinct characters!");
    }

    for(char c: countsTable) {
        EncodingTreeNode* node = new EncodingTreeNode(c);
        pq.enqueue(node, countsTable[c]);
    }

    while(pq.size() > 1) {
        // take 2 smallest and merge
        int sizeNode1 = pq.peekPriority();
        EncodingTreeNode* node1 = pq.dequeue();
        int sizeNode2 = pq.peekPriority();
        EncodingTreeNode* node2 = pq.dequeue();
        EncodingTreeNode* newNode = new EncodingTreeNode(node1, node2);
        pq.enqueue(newNode, sizeNode1+sizeNode2);
    }


    return pq.dequeue();
}

void generateTreeMapping(EncodingTreeNode* ptr, Map<char, string> &table, string bits) {
    if(ptr == nullptr) {
        return;
    }

    if(ptr->isLeaf()) {
        table[ptr->ch] = bits;
    }

    generateTreeMapping(ptr->zero, table, bits+"0");
    generateTreeMapping(ptr->one, table, bits+"1");
}

/**
 * Given a string and an encoding tree, encode the text using the tree
 * and return a Queue<Bit> of the encoded bit sequence.
 *
 * You can assume tree is a valid non-empty encoding tree and contains an
 * encoding for every character in the text.
 *
 * Builds a table for mapping char to bits then iteratively encodes all
 * characters.
 */
Queue<Bit> encodeText(EncodingTreeNode* tree, string text) {
    // Make a map of char: string of bits
    Map<char, string> encodingTable;
    generateTreeMapping(tree, encodingTable, "");

    Queue<Bit> answer;

    for(char c: text) {
        string bits = encodingTable[c];
        for(char cc: bits) {
            answer.enqueue(Bit(charToInteger(cc)));
        }
    }
    return answer;
}

/**
 * Flatten the given tree into a Queue<Bit> and Queue<char> in the manner
 * specified in the assignment writeup.
 *
 * You can assume the input queues are empty on entry to this function.
 *
 * You can assume tree is a valid well-formed encoding tree.
 *
 * Recursively flattens the tree. If the input `tree` is a leaf, enqueues 0.
 * Else, enqueue 1 and recurse flattenTree on the left then right nodes.
 */
void flattenTree(EncodingTreeNode* tree, Queue<Bit>& treeShape, Queue<char>& treeLeaves) {
    if(tree == nullptr) {
        return;
    }

    if(tree->isLeaf()) {
        treeShape.enqueue(0);
        treeLeaves.enqueue(tree->ch);
    } else {
        treeShape.enqueue(1);
        flattenTree(tree->zero, treeShape, treeLeaves);
        flattenTree(tree->one, treeShape, treeLeaves);
    }
}

/**
 * Compress the input text using Huffman coding, producing as output
 * an EncodedData containing the encoded message and flattened
 * encoding tree used.
 *
 * Reports an error if the message text does not contain at least
 * two distinct characters.
 *
 * Builds the tree using buildHuffmanTree(), flattens using flattenTree(),
 * and encodes using encodeText()
 */
EncodedData compress(string messageText) {
    EncodingTreeNode* tree = buildHuffmanTree(messageText);
    Queue<Bit> treeShape;
    Queue<char> treeLeaves;
    flattenTree(tree, treeShape, treeLeaves);
    EncodedData data;
    data.treeShape = treeShape;
    data.treeLeaves = treeLeaves;
    data.messageBits = encodeText(tree, messageText);
    deallocateTree(tree);
    return data;
}

/* * * * * * Testing Helper Functions Below This Point * * * * * */

EncodingTreeNode* createExampleTree() {
    /* Example encoding tree used in multiple test cases:
     *                *
     *              /   \
     *             T     *
     *                  / \
     *                 *   E
     *                / \
     *               R   S
     */
    // Build the tree on the heap so it remains valid after this function returns.
    EncodingTreeNode* R = new EncodingTreeNode('R');
    EncodingTreeNode* S = new EncodingTreeNode('S');
    EncodingTreeNode* RS = new EncodingTreeNode(R, S);
    EncodingTreeNode* E = new EncodingTreeNode('E');
    EncodingTreeNode* RSE = new EncodingTreeNode(RS, E);
    EncodingTreeNode* T = new EncodingTreeNode('T');
    EncodingTreeNode* root = new EncodingTreeNode(T, RSE);
    return root;
}

void deallocateTree(EncodingTreeNode* t) {
    if(t == nullptr) {
        return;
    }

    deallocateTree(t->zero);
    deallocateTree(t->one);
    delete t;
}

bool areEqual(EncodingTreeNode* a, EncodingTreeNode* b) {
    if(a == nullptr && b == nullptr) {
        return true;
    }
    if(a == nullptr || b == nullptr) {
        return false;
    }

    if(a->isLeaf() && b->isLeaf()) {
        if(a->ch != b->ch) {
            return false;
        }
    }

    return areEqual(a->zero, b->zero) && areEqual(a->zero, b->zero);
}

/* * * * * * Test Cases Below This Point * * * * * */

STUDENT_TEST("areEqual tests") {
    EXPECT(areEqual(nullptr, nullptr));

    EncodingTreeNode* t11 = new EncodingTreeNode('A');
    EncodingTreeNode* t12 = new EncodingTreeNode('B');
    EncodingTreeNode* t1 = new EncodingTreeNode(t11, t12);
    EXPECT_EQUAL(areEqual(t1, nullptr), false);


    EncodingTreeNode* t21 = new EncodingTreeNode('A');
    EncodingTreeNode* t22 = new EncodingTreeNode('B');
    EncodingTreeNode* t2 = new EncodingTreeNode(t21, t22);
    EXPECT(areEqual(t1,t2));

    EncodingTreeNode* t3 = createExampleTree();
    EXPECT_EQUAL(areEqual(t3, t1), false);

    EncodingTreeNode* t4 = createExampleTree();
    EXPECT(areEqual(t3, t4));

    EXPECT_EQUAL(areEqual(t3, t3->one), false);

    deallocateTree(t1);
    deallocateTree(t2);
    deallocateTree(t3);
    deallocateTree(t4);
}


STUDENT_TEST("decodeText tests") {
    EncodingTreeNode* tree = createExampleTree(); // see diagram above
    EXPECT(tree != nullptr);

    Queue<Bit> messageBits = { 0, 1, 1, 1, 0, 0 }; // E
    EXPECT_EQUAL(decodeText(tree, messageBits), "TER");

    messageBits = {}; // SET
    EXPECT_EQUAL(decodeText(tree, messageBits), "");

    deallocateTree(tree);
}

STUDENT_TEST("flatten->unflatten test") {
    EncodingTreeNode* tree = createExampleTree();

    Queue<Bit>  treeShape;
    Queue<char> treeLeaves;
    flattenTree(tree, treeShape, treeLeaves);

    EncodingTreeNode* newTree = unflattenTree(treeShape, treeLeaves);
    EXPECT(areEqual(tree, newTree));

    deallocateTree(tree);
    deallocateTree(newTree);
}

STUDENT_TEST("buildHuffmanTree test") {
    string text = "RSREEETTTT";
    EncodingTreeNode* tree1 = buildHuffmanTree(text);
    EncodingTreeNode* tree2 = buildHuffmanTree(text);

    EXPECT(areEqual(tree1, tree2));

    deallocateTree(tree1);
    deallocateTree(tree2);
}

STUDENT_TEST("compress->decompress test") {
    string text = "hello world hehehe";
    EncodedData data = compress(text);
    string decodedText = decompress(data);
    EXPECT_EQUAL(text, decodedText);

}

/* * * * * Provided Tests Below This Point * * * * */

PROVIDED_TEST("decodeText, small example encoding tree") {
    EncodingTreeNode* tree = createExampleTree(); // see diagram above
    EXPECT(tree != nullptr);

    Queue<Bit> messageBits = { 1, 1 }; // E
    EXPECT_EQUAL(decodeText(tree, messageBits), "E");

    messageBits = { 1, 0, 1, 1, 1, 0 }; // SET
    EXPECT_EQUAL(decodeText(tree, messageBits), "SET");

    messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1}; // STREETS
    EXPECT_EQUAL(decodeText(tree, messageBits), "STREETS");

    deallocateTree(tree);
}

PROVIDED_TEST("unflattenTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    Queue<Bit>  treeShape  = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> treeLeaves = { 'T', 'R', 'S', 'E' };
    EncodingTreeNode* tree = unflattenTree(treeShape, treeLeaves);

    EXPECT(areEqual(tree, reference));

    deallocateTree(tree);
    deallocateTree(reference);
}

PROVIDED_TEST("decompress, small example input") {
    EncodedData data = {
        { 1, 0, 1, 1, 0, 0, 0 }, // treeShape
        { 'T', 'R', 'S', 'E' },  // treeLeaves
        { 0, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 1 } // messageBits
    };

    EXPECT_EQUAL(decompress(data), "TRESS");
}

PROVIDED_TEST("buildHuffmanTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    EncodingTreeNode* tree = buildHuffmanTree("STREETTEST");
    EXPECT(areEqual(tree, reference));

    deallocateTree(reference);
    deallocateTree(tree);
}

PROVIDED_TEST("encodeText, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above

    Queue<Bit> messageBits = { 1, 1 }; // E
    EXPECT_EQUAL(encodeText(reference, "E"), messageBits);

    messageBits = { 1, 0, 1, 1, 1, 0 }; // SET
    EXPECT_EQUAL(encodeText(reference, "SET"), messageBits);

    messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 1 }; // STREETS
    EXPECT_EQUAL(encodeText(reference, "STREETS"), messageBits);

    deallocateTree(reference);
}

PROVIDED_TEST("flattenTree, small example encoding tree") {
    EncodingTreeNode* reference = createExampleTree(); // see diagram above
    Queue<Bit>  expectedShape  = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> expectedLeaves = { 'T', 'R', 'S', 'E' };

    Queue<Bit>  treeShape;
    Queue<char> treeLeaves;
    flattenTree(reference, treeShape, treeLeaves);

    EXPECT_EQUAL(treeShape,  expectedShape);
    EXPECT_EQUAL(treeLeaves, expectedLeaves);

    deallocateTree(reference);
}

PROVIDED_TEST("compress, small example input") {
    EncodedData data = compress("STREETTEST");
    Queue<Bit>  treeShape   = { 1, 0, 1, 1, 0, 0, 0 };
    Queue<char> treeChars   = { 'T', 'R', 'S', 'E' };
    Queue<Bit>  messageBits = { 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 0, 1, 0 };

    EXPECT_EQUAL(data.treeShape, treeShape);
    EXPECT_EQUAL(data.treeLeaves, treeChars);
    EXPECT_EQUAL(data.messageBits, messageBits);
}

PROVIDED_TEST("Test end-to-end compress -> decompress") {
    Vector<string> inputs = {
        "HAPPY HIP HOP",
        "Nana Nana Nana Nana Nana Nana Nana Nana Batman",
        "Research is formalized curiosity. It is poking and prying with a purpose. – Zora Neale Hurston",
    };

    for (string input: inputs) {
        EncodedData data = compress(input);
        string output = decompress(data);

        EXPECT_EQUAL(input, output);
    }
}
