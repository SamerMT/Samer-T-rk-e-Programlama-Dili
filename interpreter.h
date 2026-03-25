#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "token.h"
#include <vector>
#include <map>
#include <string>

class Interpreter {
public:
    Interpreter(const std::vector<Token>& tokens);

    std::string execute();

private:
    std::vector<Token> tokens;
    size_t pos;

    struct Variable {
        std::string type;
        int intValue;
        std::string stringValue;
    };

    std::map<std::string, Variable> variables;

    void advance();
    Token currentToken();
private:
    void executeStatement(std::stringstream& output);
    void executeVar();
    void executeYaz(std::stringstream& output);
    void executeIf(std::stringstream& output);
    void executeWhile(std::stringstream& output);
    void executeFor(std::stringstream& output);
    void executeTur(std::stringstream& output);
    void executeBoyut(std::stringstream& output);
    void executeOku(std::stringstream& output);

    int evaluateExpression();
    bool evaluateCondition();
};

#endif