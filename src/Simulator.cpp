#include "Simulator.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>

bool Simulator::run(Circuit& circuit, std::string& errorMessage) {
    if (!circuit.isValid(errorMessage)) {
        return false;
    }

    std::vector<std::string> order = circuit.getTopologicalOrder();
    
    for (const auto& id : order) {
        Gate* gate = circuit.getGate(id);
        if (gate->getType() != GateType::INPUT) {
            gate->clearInputs();
            std::vector<std::string> predecessors = circuit.getPredecessors(id);
            for (const auto& predId : predecessors) {
                gate->addInput(circuit.getGate(predId)->getOutput());
            }
            gate->evaluate();
        }
    }
    return true;
}

void Simulator::generateTruthTable(Circuit& circuit) {
    std::string errMsg;
    if (!circuit.isValid(errMsg)) {
        std::cerr << "Error: " << errMsg << std::endl;
        return;
    }

    std::vector<std::string> inputs = circuit.getInputs();
    std::vector<std::string> outputs = circuit.getOutputs();

    if (inputs.empty()) {
        std::cout << "No input pins found." << std::endl;
        return;
    }

    // Print Header
    std::cout << "\nTruth Table:" << std::endl;
    for (const auto& in : inputs) std::cout << "| " << std::setw(3) << in << " ";
    std::cout << "| |";
    for (const auto& out : outputs) std::cout << " " << std::setw(3) << out << " |";
    std::cout << std::endl;

    for (size_t i = 0; i < (inputs.size() + outputs.size()) * 6 + 3; ++i) std::cout << "-";
    std::cout << std::endl;

    // Generate combinations
    int numCombinations = std::pow(2, inputs.size());
    for (int i = 0; i < numCombinations; ++i) {
        // Set inputs
        for (size_t j = 0; j < inputs.size(); ++j) {
            int val = (i >> (inputs.size() - 1 - j)) & 1;
            circuit.setInputValue(inputs[j], val);
        }

        // Simulate
        run(circuit, errMsg);

        // Print row
        for (size_t j = 0; j < inputs.size(); ++j) {
            int val = (i >> (inputs.size() - 1 - j)) & 1;
            std::cout << "| " << std::setw(3) << val << " ";
        }
        std::cout << "| |";
        for (const auto& out : outputs) {
            std::cout << " " << std::setw(3) << circuit.getGate(out)->getOutput() << " |";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void Simulator::printCircuitState(const Circuit& circuit) {
    std::cout << "\nCircuit State:" << std::endl;
    for (auto const& pair : circuit.getAllGates()) {
        std::cout << "Gate " << std::setw(5) << pair.first << " (" << std::setw(6) << Gate::typeToString(pair.second->getType()) 
                  << "): Output = " << pair.second->getOutput() << std::endl;
    }
}
