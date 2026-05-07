#ifndef GATE_H
#define GATE_H

#include <vector>
#include <string>
#include <memory>

enum class GateType {
    AND,
    OR,
    NOT,
    XOR,
    NAND,
    NOR,
    XNOR,
    INPUT,
    OUTPUT
};

class Gate {
protected:
    std::string id;
    GateType type;
    std::vector<int> inputs;
    int output;

public:
    Gate(const std::string& id, GateType type);
    virtual ~Gate() = default;

    std::string getId() const { return id; }
    GateType getType() const { return type; }
    void setInput(size_t index, int value);
    void addInput(int value);
    void clearInputs();
    int getOutput() const { return output; }
    size_t getInputCount() const { return inputs.size(); }
    
    virtual void evaluate() = 0;
    
    static std::string typeToString(GateType type);
    static GateType stringToType(const std::string& typeStr);
};

class AndGate : public Gate {
public:
    AndGate(const std::string& id) : Gate(id, GateType::AND) {}
    void evaluate() override;
};

class OrGate : public Gate {
public:
    OrGate(const std::string& id) : Gate(id, GateType::OR) {}
    void evaluate() override;
};

class NotGate : public Gate {
public:
    NotGate(const std::string& id) : Gate(id, GateType::NOT) {}
    void evaluate() override;
};

class XorGate : public Gate {
public:
    XorGate(const std::string& id) : Gate(id, GateType::XOR) {}
    void evaluate() override;
};

class NandGate : public Gate {
public:
    NandGate(const std::string& id) : Gate(id, GateType::NAND) {}
    void evaluate() override;
};

class NorGate : public Gate {
public:
    NorGate(const std::string& id) : Gate(id, GateType::NOR) {}
    void evaluate() override;
};

class XnorGate : public Gate {
public:
    XnorGate(const std::string& id) : Gate(id, GateType::XNOR) {}
    void evaluate() override;
};

class InputPin : public Gate {
public:
    InputPin(const std::string& id) : Gate(id, GateType::INPUT) {}
    void setOutput(int value) { output = value; }
    void evaluate() override {} // Output is set externally
};

class OutputPin : public Gate {
public:
    OutputPin(const std::string& id) : Gate(id, GateType::OUTPUT) {}
    void evaluate() override { if (!inputs.empty()) output = inputs[0]; }
};

#endif // GATE_H
