/*
* This file implements "grammarGenerate", a function which generates random
* sentences from a grammar using recursion. A grammar is a way of describing
* the syntax and symbols of a formal language, which is a set of words and/or
* symbols along  with a set of rules, collectively called the syntax of the
* language, defining how those symbols may be used together. This function
* uses an input file for a given language grammar written in Backus-Naur Form (BNF),
* turning its contents into a data structure then randomly generating elements of the
* grammar through recursion.
*/

#include "grammarsolver.h"
#include "map.h"
#include "vector.h"
#include "simpio.h"
#include "filelib.h"
#include "strlib.h"
using namespace std;

/* Function Prototypes */
void readFile(istream& input, Map<string, Vector<string>>& fileMap);
string genText(Map<string, Vector<string>>& map, string symbol);

/*
 * Function: grammarGenerate()
 * ---------------------------
 * This function generates random sentences from a grammar using recursion. As parameters
 * it takes a reference to the input file stream, a symbol to randomly generate and the
 * number of times to generate it, and the function returns the random expansions of the given
 * symbo as a Vector of strings.
 */
Vector<string> grammarGenerate(istream& input, string symbol, int times) {
    Map<string, Vector<string>> fileMap;
    readFile(input, fileMap);
    Vector<string> v;
    for(int i = 0; i < times; i++) { // execute random generation and expansion
        v.add(genText(fileMap, symbol));
    }
    return v;
}

/*
 *Function: readFile()
 * ------------------
 * This helper function reads the contents of an input file with a grammar in Backus-Naur Form
 * and turns its contents into a data structure. The BNF description of a language consists of
 * a set of derivation rules, where each rule names a symbol and the legal transformations that
 * can be performed between that symbol and other constructs in the languag. For parameters,
 * this function takes a reference to the input file stream, and a reference to a map for storing
 * the non-terminal and its relevant expansion rules. The map is passed by reference as it is modified
 * in this function, and for efficiency in passing the collection.
 */
void readFile(istream& input, Map<string, Vector<string>>& fileMap) {
    string line;
    while(getline(input, line)) { // read file
        Vector<string> full = stringSplit(line, "::="); // split string into its non-terminal and rules
        Vector<string> rules = stringSplit(full[1], "|"); // split up each rule
        if(!fileMap.containsKey(full[0])) {
            fileMap[full[0]] = rules; // load rules for each line into map
        } else {
             throw "string exception. Cannot have more than one line for the same non-terminal.";
        }
    }
}

/*
 *Function: genText()
 * ------------------
 * This function randomly generates elements of the BNF grammar using recursion, and returns
 * the trimmed final string. As parameters, this function takes a reference to the map containing
 * the file loaded in through the readFile function, since it is needed for the random generation
 * but inefficient to pass by value, and also takes a string for the symbol to randomly generate,
 * passed by value since it is not modified and quick to pass.
 */
string genText(Map<string, Vector<string>>& map, string symbol) {
    if(!map.containsKey(symbol)) {
        return symbol;
       }
    string final;
    int max = map[symbol].size() -1;
        int r = randomInteger(0, max);
     Vector<string> options = map[symbol]; // create vector of options for the given symbol
    string rule = options[r]; // create a string of the rule for the randomly chosen element
    Vector<string> nts = stringSplit(rule, " ");
    for(int i = 0; i <nts.size(); i++) {
        string str =  nts[i];
        final += genText(map, str); // build up the final string to be returned
        final += " ";
    }
    return trim(final);
}
