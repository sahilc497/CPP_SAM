#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Circuit.h"

class Simulator {
public:
    Simulator() = default;

    bool run(Circuit& circuit, std::string& errorMessage);
    void generateTruthTable(Circuit& circuit);
    void printCircuitState(const Circuit& circuit);
};

#endif // SIMULATOR_H
