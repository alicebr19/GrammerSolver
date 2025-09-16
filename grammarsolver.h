/*
 * This file declares necessary function prototypes, so that other files
 * are able to call the recursive functions written.
 */

#ifndef _grammarsolver_h
#define _grammarsolver_h

#include <iostream>
#include <string>
#include "vector.h"

// function prototype declarations
Vector<std::string> grammarGenerate(std::istream& input, std::string symbol, int times);

#endif // _grammarsolver_h
