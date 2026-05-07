#include "Circuit.h"
#include <algorithm>
#include <queue>
#include <iostream>

void Circuit::addGate(const std::string& id, GateType type) {
    if (gates.find(id) != gates.end()) return;

    std::unique_ptr<Gate> gate;
    switch (type) {
        case GateType::AND: gate = std::make_unique<AndGate>(id); break;
        case GateType::OR: gate = std::make_unique<OrGate>(id); break;
        case GateType::NOT: gate = std::make_unique<NotGate>(id); break;
        case GateType::XOR: gate = std::make_unique<XorGate>(id); break;
        case GateType::NAND: gate = std::make_unique<NandGate>(id); break;
        case GateType::NOR: gate = std::make_unique<NorGate>(id); break;
        case GateType::XNOR: gate = std::make_unique<XnorGate>(id); break;
        case GateType::INPUT: gate = std::make_unique<InputPin>(id); break;
        case GateType::OUTPUT: gate = std::make_unique<OutputPin>(id); break;
    }
    gates[id] = std::move(gate);
}

bool Circuit::connect(const std::string& srcId, const std::string& destId) {
    if (gates.find(srcId) == gates.end() || gates.find(destId) == gates.end()) {
        return false;
    }
    
    // Check if source is OUTPUT pin or destination is INPUT pin (invalid)
    if (gates[srcId]->getType() == GateType::OUTPUT) return false;
    if (gates[destId]->getType() == GateType::INPUT) return false;

    adj[srcId].push_back(destId);
    revAdj[destId].push_back(srcId);
    return true;
}

Gate* Circuit::getGate(const std::string& id) {
    auto it = gates.find(id);
    if (it != gates.end()) return it->second.get();
    return nullptr;
}

std::vector<std::string> Circuit::getPredecessors(const std::string& id) const {
    auto it = revAdj.find(id);
    if (it != revAdj.end()) return it->second;
    return {};
}

std::vector<std::string> Circuit::getInputs() const {
    std::vector<std::string> inputs;
    for (auto const& pair : gates) {
        if (pair.second->getType() == GateType::INPUT) {
            inputs.push_back(pair.first);
        }
    }
    std::sort(inputs.begin(), inputs.end());
    return inputs;
}

std::vector<std::string> Circuit::getOutputs() const {
    std::vector<std::string> outputs;
    for (auto const& pair : gates) {
        if (pair.second->getType() == GateType::OUTPUT) {
            outputs.push_back(pair.first);
        }
    }
    std::sort(outputs.begin(), outputs.end());
    return outputs;
}

bool Circuit::hasCycleUtil(const std::string& id, std::map<std::string, bool>& visited, std::map<std::string, bool>& recStack) {
    if (!visited[id]) {
        visited[id] = true;
        recStack[id] = true;

        for (const auto& neighbor : adj[id]) {
            if (!visited[neighbor] && hasCycleUtil(neighbor, visited, recStack))
                return true;
            else if (recStack[neighbor])
                return true;
        }
    }
    recStack[id] = false;
    return false;
}

bool Circuit::isValid(std::string& errorMessage) {
    std::map<std::string, bool> visited;
    std::map<std::string, bool> recStack;
    
    for (auto const& pair : gates) {
        visited[pair.first] = false;
        recStack[pair.first] = false;
    }

    for (auto const& pair : gates) {
        if (hasCycleUtil(pair.first, visited, recStack)) {
            errorMessage = "Cycle detected in circuit at gate: " + pair.first;
            return false;
        }
    }
    
    // Check for floating inputs (except for INPUT pins)
    for (auto const& pair : gates) {
        if (pair.second->getType() != GateType::INPUT && revAdj[pair.first].empty()) {
            errorMessage = "Floating input detected at gate: " + pair.first;
            return false;
        }
    }

    return true;
}

std::vector<std::string> Circuit::getTopologicalOrder() {
    std::map<std::string, int> inDegree;
    for (auto const& pair : gates) {
        inDegree[pair.first] = revAdj[pair.first].size();
    }

    std::queue<std::string> q;
    for (auto const& pair : inDegree) {
        if (pair.second == 0) q.push(pair.first);
    }

    std::vector<std::string> order;
    while (!q.empty()) {
        std::string u = q.front();
        q.pop();
        order.push_back(u);

        for (const auto& v : adj[u]) {
            inDegree[v]--;
            if (inDegree[v] == 0) q.push(v);
        }
    }

    return order;
}

void Circuit::setInputValue(const std::string& id, int value) {
    auto gate = getGate(id);
    if (gate && gate->getType() == GateType::INPUT) {
        static_cast<InputPin*>(gate)->setOutput(value);
    }
}

void Circuit::clearAllInputs() {
    for (auto const& pair : gates) {
        pair.second->clearInputs();
    }
}

void Circuit::printStructure() const {
    std::cout << "\n--- Circuit Structure ---\n";
    for (auto const& pair : gates) {
        std::cout << "Gate " << pair.first << " [" << Gate::typeToString(pair.second->getType()) << "]";
        auto it = revAdj.find(pair.first);
        if (it != revAdj.end() && !it->second.empty()) {
            std::cout << " <- Inputs: ";
            for (const auto& inputId : it->second) {
                std::cout << inputId << " ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "-------------------------\n";
}
