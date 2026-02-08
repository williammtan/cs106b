#include <cctype>
#include <fstream>
#include <string>
#include "console.h"
#include "strlib.h"
#include "filelib.h"
#include "simpio.h"
#include "vector.h"
#include "map.h"
#include "SimpleTest.h" // IWYU pragma: keep (needed to quiet spurious warning)
using namespace std;

/* This function is intended to return a string which
 * includes only the letter characters from the original
 * (all non-letter characters are excluded)
 *
 * WARNING: The provided code is buggy!
 *
 * Use test cases to identify which inputs to this function
 * are incorrectly handled. Then, remove this comment and
 * replace it with a description of the bug you fixed.
 */
string lettersOnly(string s) {
    // Extract only letters from string
    string result;
    for (int i = 0; i < s.length(); i++) {
        if (isalpha(s[i])) {
            result += s[i];
        }
    }
    return result;
}

string extractLettersLowercase(string s) {
    // Extract only the letters from the surname, discarding all non-letters (no dashes, spaces, apostrophes, …).
    // lettersOnly + lowercase
    return toLowerCase(lettersOnly(s));
}

string encodeLettersToDigits(string s) {
    // Encode each letter as a digit using the table below.
    Map<char, char> m;
    m['a'] = '0';
    m['e'] = '0';
    m['i'] = '0';
    m['o'] = '0';
    m['u'] = '0';
    m['h'] = '0';
    m['w'] = '0';
    m['y'] = '0';

    m['b'] = '1';
    m['f'] = '1';
    m['p'] = '1';
    m['v'] = '1';

    m['c'] = '2';
    m['g'] = '2';
    m['j'] = '2';
    m['k'] = '2';
    m['q'] = '2';
    m['s'] = '2';
    m['x'] = '2';
    m['z'] = '2';

    m['d'] = '3';
    m['t'] = '3';

    m['l'] = '4';

    m['m'] = '5';
    m['n'] = '5';

    m['r'] = '6';

    for(auto &x: s) {
        x = m[x];
    }
    return s;
}

string compressAdjacentLetters(string s) {
    // Coalesce adjacent duplicate digits from the code (e.g. 222025 becomes 2025).
    string newS = "";
    char lastS = '-';
    for(auto x: s) {
        if(x!=lastS) {
            newS+=x;
            lastS = x;
        }
    }
    return newS;
}

string replaceFirstDigit(string s, string firstLetter) {
    // Replace the first digit of the code with the first letter of the original name, converting to uppercase.
    return s.replace(0, 1, toUpperCase(firstLetter));
}

string discardZeros(string s) {
    // Discard any zeros from the code.
    string newS = "";
    for(auto x: s) {
        if(x != '0') {
            newS += x;
        }
    }
    return newS;
}

string standardizeToFour(string s) {
    // Make the code exactly length 4 by padding with zeros or truncating the excess.
    if(s.size() < 4) {
        // pad
        s += string(4-s.size(),'0');
    } else if(s.size() > 4) {
        s = s.erase(4, s.size()-4);
    }
    return s;
}


string soundex(string s) {
    // Converts a string into it's soundex
    string firstChar = string(1, s[0]);
    s = extractLettersLowercase(s);
    s = encodeLettersToDigits(s);
    s = compressAdjacentLetters(s);
    s = replaceFirstDigit(s, firstChar);
    s = discardZeros(s);
    s = standardizeToFour(s);
    return s;
}

void soundexSearch(string filepath) {
    // Indexes a list of names into a allNames database (svector), prompts users for surname, and find matches of their surname in the allNames database
    ifstream in;
    Vector<string> allNames;
    Vector<string> allCodenames;

    if (openFile(in, filepath)) {
        allNames = readLines(in);
    }
    cout << "Read file " << filepath << ", "
         << allNames.size() << " names found." << endl;

    for(auto x: allNames) {
        allCodenames.add(soundex(x));
    }

    // The names read from file are now stored in Vector allNames
    string name = getLine("Enter a surname (RETURN to quit): ");
    while(name != "") {
        name = soundex(name);
        cout << "Soundex code is " << name << endl;
        Vector<string> avail;
        for(int i=0;i < allCodenames.size();i++) {
            if(name == allCodenames[i]) {
                avail.add(allNames[i]);
            }
        }
        avail.sort();
        cout << "Matches from database: " << avail << endl << endl;
        name = getLine("Enter a surname (RETURN to quit): ");
    }
    cout << "All done!";

}


/* * * * * * Test Cases * * * * * */


PROVIDED_TEST("Test exclude of punctuation, digits, and spaces") {
    string s = "O'Hara";
    string result = lettersOnly(s);
    EXPECT_EQUAL(result, "OHara");
    s = "Planet9";
    result = lettersOnly(s);
    EXPECT_EQUAL(result, "Planet");
    s = "tl dr";
    result = lettersOnly(s);
    EXPECT_EQUAL(result, "tldr");
}


PROVIDED_TEST("Sample inputs from handout") {
    EXPECT_EQUAL(soundex("Curie"), "C600");
    EXPECT_EQUAL(soundex("O'Conner"), "O256");
}

PROVIDED_TEST("hanrahan is in lowercase") {
    EXPECT_EQUAL(soundex("hanrahan"), "H565");
}

PROVIDED_TEST("DRELL is in uppercase") {
    EXPECT_EQUAL(soundex("DRELL"), "D640");
}

PROVIDED_TEST("Liu has to be padded with zeros") {
    EXPECT_EQUAL(soundex("Liu"), "L000");
}

PROVIDED_TEST("Tessier-Lavigne has a hyphen") {
    EXPECT_EQUAL(soundex("Tessier-Lavigne"), "T264");
}

PROVIDED_TEST("Au consists of only vowels") {
    EXPECT_EQUAL(soundex("Au"), "A000");
}

PROVIDED_TEST("Egilsdottir is long and starts with a vowel") {
    EXPECT_EQUAL(soundex("Egilsdottir"), "E242");
}

PROVIDED_TEST("Jackson has three adjcaent duplicate codes") {
    EXPECT_EQUAL(soundex("Jackson"), "J250");
}

PROVIDED_TEST("Schwarz begins with a pair of duplicate codes") {
    EXPECT_EQUAL(soundex("Schwarz"), "S620");
}

PROVIDED_TEST("Van Niekerk has a space between repeated n's") {
    EXPECT_EQUAL(soundex("Van Niekerk"), "V526");
}

PROVIDED_TEST("Wharton begins with Wh") {
    EXPECT_EQUAL(soundex("Wharton"), "W635");
}

PROVIDED_TEST("Ashcraft is not a special case") {
    // Some versions of Soundex make special case for consecutive codes split by hw
    // We do not make this special case, just treat same as codes split by vowel
    EXPECT_EQUAL(soundex("Ashcraft"), "A226");
}

STUDENT_TEST("lettersOnly bug") {
    EXPECT_EQUAL(lettersOnly(""), "");
}


STUDENT_TEST("step 1 test") {
    EXPECT_EQUAL(extractLettersLowercase("curie_nnn"), "curiennn");
}

STUDENT_TEST("step 2 test") {
    EXPECT_EQUAL(encodeLettersToDigits("curie"), "20600");
}


STUDENT_TEST("step 3 test") {
    EXPECT_EQUAL(compressAdjacentLetters("222025"), "2025");
    EXPECT_EQUAL(compressAdjacentLetters("2220255"), "2025");
    EXPECT_EQUAL(compressAdjacentLetters("20255"), "2025");
}


STUDENT_TEST("step 4 test") {
    EXPECT_EQUAL(replaceFirstDigit("2025", "c"), "C025");
    EXPECT_EQUAL(replaceFirstDigit("2025", "C"), "C025");
    EXPECT_EQUAL(replaceFirstDigit("2", "C"), "C");
}

STUDENT_TEST("step 5 test") {
    EXPECT_EQUAL(discardZeros("C025"), "C25");
}


STUDENT_TEST("step 6 test") {
    EXPECT_EQUAL(standardizeToFour("C255"), "C255");
    EXPECT_EQUAL(standardizeToFour("C2550"), "C255");
    EXPECT_EQUAL(standardizeToFour("C25"), "C250");
}


STUDENT_TEST("soundex test") {
    EXPECT_EQUAL(soundex("Curie"), "C600");
    EXPECT_EQUAL(soundex("O’Conner"), "O256");
}


