#include "Gate.h"
#include <numeric>

Gate::Gate(const std::string& id, GateType type) : id(id), type(type), output(0) {}

void Gate::setInput(size_t index, int value) {
    if (index < inputs.size()) {
        inputs[index] = value;
    }
}

void Gate::addInput(int value) {
    inputs.push_back(value);
}

void Gate::clearInputs() {
    inputs.clear();
}

std::string Gate::typeToString(GateType type) {
    switch (type) {
        case GateType::AND: return "AND";
        case GateType::OR: return "OR";
        case GateType::NOT: return "NOT";
        case GateType::XOR: return "XOR";
        case GateType::NAND: return "NAND";
        case GateType::NOR: return "NOR";
        case GateType::XNOR: return "XNOR";
        case GateType::INPUT: return "INPUT";
        case GateType::OUTPUT: return "OUTPUT";
        default: return "UNKNOWN";
    }
}

GateType Gate::stringToType(const std::string& typeStr) {
    if (typeStr == "AND") return GateType::AND;
    if (typeStr == "OR") return GateType::OR;
    if (typeStr == "NOT") return GateType::NOT;
    if (typeStr == "XOR") return GateType::XOR;
    if (typeStr == "NAND") return GateType::NAND;
    if (typeStr == "NOR") return GateType::NOR;
    if (typeStr == "XNOR") return GateType::XNOR;
    if (typeStr == "INPUT") return GateType::INPUT;
    return GateType::OUTPUT;
}

void AndGate::evaluate() {
    if (inputs.empty()) {
        output = 0;
        return;
    }
    output = 1;
    for (int val : inputs) {
        if (val == 0) {
            output = 0;
            break;
        }
    }
}

void OrGate::evaluate() {
    output = 0;
    for (int val : inputs) {
        if (val == 1) {
            output = 1;
            break;
        }
    }
}

void NotGate::evaluate() {
    if (inputs.empty()) output = 1; // NOT 0 = 1
    else output = (inputs[0] == 0) ? 1 : 0;
}

void XorGate::evaluate() {
    int count = 0;
    for (int val : inputs) {
        if (val == 1) count++;
    }
    output = (count % 2 == 1) ? 1 : 0;
}

void NandGate::evaluate() {
    if (inputs.empty()) {
        output = 1;
        return;
    }
    int andResult = 1;
    for (int val : inputs) {
        if (val == 0) {
            andResult = 0;
            break;
        }
    }
    output = (andResult == 0) ? 1 : 0;
}

void NorGate::evaluate() {
    int orResult = 0;
    for (int val : inputs) {
        if (val == 1) {
            orResult = 1;
            break;
        }
    }
    output = (orResult == 0) ? 1 : 0;
}

void XnorGate::evaluate() {
    int count = 0;
    for (int val : inputs) {
        if (val == 1) count++;
    }
    output = (count % 2 == 0) ? 1 : 0;
}
