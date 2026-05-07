#ifndef PARSER_H
#define PARSER_H

#include "Circuit.h"
#include <string>
#include <vector>
#include <stack>

class Parser {
private:
    int gateCount;
    std::string getNextGateId();
    
    int getPrecedence(const std::string& op);
    bool isOperator(const std::string& token);
    std::vector<std::string> tokenize(const std::string& expr);

public:
    Parser() : gateCount(0) {}

    bool parseExpression(const std::string& expr, Circuit& circuit, std::string& errorMessage);
};

#endif // PARSER_H
