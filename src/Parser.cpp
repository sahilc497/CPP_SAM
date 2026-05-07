#include "Parser.h"
#include <sstream>
#include <cctype>
#include <algorithm>
#include <iostream>

std::string Parser::getNextGateId() {
    return "G" + std::to_string(++gateCount);
}

int Parser::getPrecedence(const std::string& op) {
    if (op == "NOT" || op == "!") return 3;
    if (op == "AND" || op == "&" || op == "NAND") return 2;
    if (op == "OR" || op == "|" || op == "NOR" || op == "XOR" || op == "^" || op == "XNOR") return 1;
    return 0;
}

bool Parser::isOperator(const std::string& token) {
    return token == "AND" || token == "OR" || token == "NOT" || token == "XOR" ||
           token == "NAND" || token == "NOR" || token == "XNOR" ||
           token == "!" || token == "&" || token == "|" || token == "^";
}

std::vector<std::string> Parser::tokenize(const std::string& expr) {
    std::vector<std::string> tokens;
    std::string current;
    for (size_t i = 0; i < expr.length(); ++i) {
        char c = expr[i];
        if (std::isspace(c)) {
            if (!current.empty()) { tokens.push_back(current); current.clear(); }
            continue;
        }
        if (c == '(' || c == ')' || c == '!' || c == '&' || c == '|' || c == '^') {
            if (!current.empty()) { tokens.push_back(current); current.clear(); }
            tokens.push_back(std::string(1, c));
        } else {
            current += c;
        }
    }
    if (!current.empty()) tokens.push_back(current);
    return tokens;
}

bool Parser::parseExpression(const std::string& expr, Circuit& circuit, std::string& errorMessage) {
    std::vector<std::string> tokens = tokenize(expr);
    std::stack<std::string> ops;
    std::stack<std::string> values; // Holds IDs of gates/inputs
    
    gateCount = 0;

    auto applyOp = [&]() {
        if (ops.empty()) return false;
        std::string op = ops.top();
        ops.pop();

        if (op == "NOT" || op == "!") {
            if (values.empty()) return false;
            std::string val = values.top();
            values.pop();
            std::string newId = getNextGateId();
            circuit.addGate(newId, GateType::NOT);
            circuit.connect(val, newId);
            values.push(newId);
        } else {
            if (values.size() < 2) return false;
            std::string right = values.top(); values.pop();
            std::string left = values.top(); values.pop();
            std::string newId = getNextGateId();
            
            GateType type;
            if (op == "AND" || op == "&") type = GateType::AND;
            else if (op == "OR" || op == "|") type = GateType::OR;
            else if (op == "XOR" || op == "^") type = GateType::XOR;
            else if (op == "NAND") type = GateType::NAND;
            else if (op == "NOR") type = GateType::NOR;
            else if (op == "XNOR") type = GateType::XNOR;
            else return false;

            circuit.addGate(newId, type);
            circuit.connect(left, newId);
            circuit.connect(right, newId);
            values.push(newId);
        }
        return true;
    };

    for (const auto& token : tokens) {
        if (token == "(") {
            ops.push(token);
        } else if (token == ")") {
            while (!ops.empty() && ops.top() != "(") {
                if (!applyOp()) { errorMessage = "Invalid expression"; return false; }
            }
            if (ops.empty()) { errorMessage = "Mismatched parentheses"; return false; }
            ops.pop();
        } else if (isOperator(token)) {
            while (!ops.empty() && ops.top() != "(" && getPrecedence(ops.top()) >= getPrecedence(token)) {
                if (!applyOp()) { errorMessage = "Invalid expression"; return false; }
            }
            ops.push(token);
        } else {
            // It's an operand (input pin)
            if (circuit.getGate(token) == nullptr) {
                circuit.addGate(token, GateType::INPUT);
            }
            values.push(token);
        }
    }

    while (!ops.empty()) {
        if (ops.top() == "(") { errorMessage = "Mismatched parentheses"; return false; }
        if (!applyOp()) { errorMessage = "Invalid expression"; return false; }
    }

    if (values.size() != 1) {
        errorMessage = "Invalid expression structure";
        return false;
    }

    // The last value is the final output of the expression
    std::string finalOutput = values.top();
    std::string outPin = "OUT";
    circuit.addGate(outPin, GateType::OUTPUT);
    circuit.connect(finalOutput, outPin);

    return true;
}
