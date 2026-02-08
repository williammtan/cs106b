#include <iostream>
#include <fstream>
#include "error.h"
#include "filelib.h"
#include "map.h"
#include "search.h"
#include "set.h"
#include "simpio.h"
#include "strlib.h"
#include "vector.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;


// Clean tokens by extracting only letters and numbers and converting to lowercase
string cleanToken(string s) {
    string result = "";
    for(char c: s) {
        if(isalpha(c) || isnumber(c)) {
            result += c;
        }
    }
    return toLowerCase(result);
}

// Given a string of text, split by space, clean, and find unique values
Set<string> gatherTokens(string text) {
    Set<string> tokens;
    Vector<string> tokensSplit = stringSplit(text, ' ');
    for(string token: tokensSplit) {
        string cleanedToken = cleanToken(token);
        if(cleanedToken != "") {
            tokens.add(cleanedToken);
        }
    }
    return tokens;
}

// Builds the inverted index by reading `dbfile` and running gatherTokens to process tokens and indexing in `index`.
int buildIndex(string dbfile, Map<string, Set<string>>& index) {
    ifstream in;

    if (!openFile(in, dbfile))
        error("Cannot open file named " + dbfile);

    Vector<string> lines = stringSplit(readEntire(in), '\n');
    for(int i=0;i<lines.size();i+=2) {
        string url = lines[i];
        string text = lines[i+1];
        Set<string> tokens = gatherTokens(text);
        for(string token: tokens) {
            index[token].add(url);
        }
    }
    return (lines.size()/2);
}

// Given a query with multiple search terms, split, and index the inverted set repeatedly for each search term
Set<string> findQueryMatches(Map<string, Set<string>>& index, string query) {
    Vector<string> querySplitted = stringSplit(query, " ");
    Set<string> result;
    for(int i=0;i<querySplitted.size();i++) {
        string token = querySplitted[i];
        string tokenCleaned = cleanToken(token);
        char firstChar = token[0];
        Set<string> tokenHits = index[tokenCleaned];
        if(firstChar == '+') {
            result.intersect(tokenHits);
        } else if(firstChar == '-') {
            result.difference(tokenHits);
        } else {
            result.unionWith(tokenHits);
        }
    }

    return result;
}

// Runs a command line search engine calling findQueryMatches for each user query
void searchEngine(string dbfile) {
    Map<string, Set<string>> index;
    cout << "Stand by while building index..." << endl;
    int numPages = buildIndex(dbfile, index);
    cout << "Indexed " << numPages << " pages containing " << index.size() << " unique terms." << endl;

    string query = "";
    while(true) {
        cout << endl << "Enter query sentence (RETURN/ENTER to quit): ";
        getline(cin, query);

        if(query == "") {
            break;
        }

        // process query
        Set<string> queryMatches = findQueryMatches(index, query);
        cout << "Found " << queryMatches.size() << " matching pages" << endl << queryMatches << endl;
    }
}

/* * * * * * Test Cases * * * * * */

PROVIDED_TEST("cleanToken on strings of letters and digits") {
    EXPECT_EQUAL(cleanToken("hello"), "hello");
    EXPECT_EQUAL(cleanToken("WORLD"), "world");
    EXPECT_EQUAL(cleanToken("CS106B"), "cs106b");
}

PROVIDED_TEST("cleanToken on strings containing punctuation") {
    EXPECT_EQUAL(cleanToken("/hello/"), "hello");
    EXPECT_EQUAL(cleanToken("~woRLD!"), "world");
    EXPECT_EQUAL(cleanToken("they're"), "theyre");
}

PROVIDED_TEST("cleanToken on string of only punctuation") {
    EXPECT_EQUAL(cleanToken("#$^@@.;"), "");
}

PROVIDED_TEST("gatherTokens from simple string") {
    Set<string> expected = {"go", "gophers"};
    EXPECT_EQUAL(gatherTokens("go go go gophers"), expected);
}

PROVIDED_TEST("gatherTokens correctly cleans tokens") {
    Set<string> expected = {"i", "love", "cs106b"};
    EXPECT_EQUAL(gatherTokens("I _love_ CS*106B!"), expected);
}

PROVIDED_TEST("gatherTokens from seuss, 6 unique tokens, mixed case, punctuation") {
    Set<string> tokens = gatherTokens("One Fish Two Fish *Red* fish Blue fish ** 10 RED Fish?");
    EXPECT_EQUAL(tokens.size(), 6);
    EXPECT(tokens.contains("fish"));
    EXPECT(!tokens.contains("Fish"));
}

PROVIDED_TEST("buildIndex from tiny.txt, 4 pages, 12 unique tokens") {
    Map<string, Set<string>> index;
    int nPages = buildIndex("res/tiny.txt", index);
    EXPECT_EQUAL(nPages, 4);
    EXPECT_EQUAL(index.size(), 12);
    EXPECT(index.containsKey("fish"));
}

PROVIDED_TEST("findQueryMatches from tiny.txt, single word query") {
    Map<string, Set<string>> index;
    buildIndex("res/tiny.txt", index);
    Set<string> matchesRed = findQueryMatches(index, "red");
    EXPECT_EQUAL(matchesRed.size(), 2);
    EXPECT(matchesRed.contains("www.dr.seuss.net"));
    Set<string> matchesHippo = findQueryMatches(index, "hippo");
    EXPECT(matchesHippo.isEmpty());
}

PROVIDED_TEST("findQueryMatches from tiny.txt, compound queries") {
    Map<string, Set<string>> index;
    buildIndex("res/tiny.txt", index);
    Set<string> matchesRedOrFish = findQueryMatches(index, "red fish");
    EXPECT_EQUAL(matchesRedOrFish.size(), 4);
    Set<string> matchesRedAndFish = findQueryMatches(index, "red +fish");
    EXPECT_EQUAL(matchesRedAndFish.size(), 1);
    Set<string> matchesRedWithoutFish = findQueryMatches(index, "red -fish");
    EXPECT_EQUAL(matchesRedWithoutFish.size(), 1);
}


// STUDENT_TEST cases
STUDENT_TEST("cleanToken on more cases") {
    EXPECT_EQUAL(cleanToken("sFEW"), "sfew");
    EXPECT_EQUAL(cleanToken("~~d~2%"), "d2");
    EXPECT_EQUAL(cleanToken("~~~2%"), "2");
    EXPECT_EQUAL(cleanToken("~~~%"), "");
}


STUDENT_TEST("buildIndex from website.txt, 4 pages, 12 unique tokens") {
    Map<string, Set<string>> index;
    TIME_OPERATION(36, buildIndex("res/website.txt", index));
}

STUDENT_TEST("findQueryMatches from tiny.txt, more tests") {
    Map<string, Set<string>> index;
    buildIndex("res/tiny.txt", index);
    Set<string> matchesFishAndBlue = findQueryMatches(index, "fish +blue");
    EXPECT_EQUAL(matchesFishAndBlue.size(), 1);
    EXPECT_EQUAL(matchesFishAndBlue, {"www.dr.seuss.net"});
    Set<string> matchesNone = findQueryMatches(index, "blah");
    EXPECT_EQUAL(matchesNone.size(), 0);
}


