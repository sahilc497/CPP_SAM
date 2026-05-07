#ifndef CIRCUIT_H
#define CIRCUIT_H

#include "Gate.h"
#include <map>
#include <vector>
#include <string>
#include <memory>

class Circuit {
private:
    std::map<std::string, std::unique_ptr<Gate>> gates;
    std::map<std::string, std::vector<std::string>> adj; // Source -> Destination
    std::map<std::string, std::vector<std::string>> revAdj; // Destination -> Source
    
    bool hasCycleUtil(const std::string& id, std::map<std::string, bool>& visited, std::map<std::string, bool>& recStack);

public:
    Circuit() = default;

    void addGate(const std::string& id, GateType type);
    bool connect(const std::string& srcId, const std::string& destId);
    
    Gate* getGate(const std::string& id);
    std::vector<std::string> getPredecessors(const std::string& id) const;
    std::vector<std::string> getInputs() const;
    std::vector<std::string> getOutputs() const;
    
    bool isValid(std::string& errorMessage);
    std::vector<std::string> getTopologicalOrder();
    
    void setInputValue(const std::string& id, int value);
    void clearAllInputs();
    void printStructure() const;
    
    const std::map<std::string, std::unique_ptr<Gate>>& getAllGates() const { return gates; }
};

#endif // CIRCUIT_H
