#pragma once
#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <vector>

class Lexer {
public:
    Lexer(const std::string& input);
    std::vector<Token> tokenize();

private:
    std::string text;
    size_t pos;
    char currentChar;

    void advance();
    void skipWhitespace();
    Token identifier();
    Token number();
    Token string();
};

#endif
