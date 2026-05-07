#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "Circuit.h"
#include "Simulator.h"
#include "Parser.h"

void printMenu() {
    std::cout << "\n========================================\n";
    std::cout << "   DIGITAL LOGIC CIRCUIT SIMULATOR      \n";
    std::cout << "========================================\n";
    std::cout << "1. Create Logic Gate\n";
    std::cout << "2. Connect Gates\n";
    std::cout << "3. Load Boolean Expression\n";
    std::cout << "4. Run Simulation\n";
    std::cout << "5. Generate Truth Table\n";
    std::cout << "6. Clear Circuit\n";
    std::cout << "7. View Circuit Structure\n";
    std::cout << "0. Exit\n";
    std::cout << "========================================\n";
    std::cout << "Select an option: ";
}

int main() {
    Circuit circuit;
    Simulator simulator;
    Parser parser;
    int choice;

    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1: {
                std::string id, type;
                std::cout << "Enter Gate ID (e.g., G1, A, OUT): ";
                std::cin >> id;
                std::cout << "Enter Type (AND, OR, NOT, XOR, NAND, NOR, XNOR, INPUT, OUTPUT): ";
                std::cin >> type;
                circuit.addGate(id, Gate::stringToType(type));
                break;
            }
            case 2: {
                std::string src, dest;
                std::cout << "Enter Source Gate ID: ";
                std::cin >> src;
                std::cout << "Enter Destination Gate ID: ";
                std::cin >> dest;
                circuit.connect(src, dest);
                break;
            }
            case 3: {
                std::string expr, errMsg;
                std::cout << "Enter Boolean Expression (e.g., (A AND B) OR C): ";
                std::cin.ignore();
                std::getline(std::cin, expr);
                if (parser.parseExpression(expr, circuit, errMsg)) {
                    std::cout << "Circuit loaded successfully!\n";
                } else {
                    std::cout << "Error: " << errMsg << "\n";
                }
                break;
            }
            case 4: {
                std::string errMsg;
                // Set input values first
                for (auto const& pair : circuit.getAllGates()) {
                    if (pair.second->getType() == GateType::INPUT) {
                        int val;
                        std::cout << "Enter value for Input " << pair.first << " (0/1): ";
                        std::cin >> val;
                        circuit.setInputValue(pair.first, val);
                    }
                }
                if (simulator.run(circuit, errMsg)) {
                    std::cout << "\nSimulation Results:\n";
                    for (auto const& pair : circuit.getAllGates()) {
                        if (pair.second->getType() == GateType::OUTPUT) {
                            std::cout << "Output " << pair.first << ": " << pair.second->getOutput() << "\n";
                        }
                    }
                } else {
                    std::cout << "Simulation Failed: " << errMsg << "\n";
                }
                break;
            }
            case 5: {
                simulator.generateTruthTable(circuit);
                break;
            }
            case 6: {
                circuit = Circuit();
                std::cout << "Circuit cleared.\n";
                break;
            }
            case 7: {
                circuit.printStructure();
                break;
            }
            default:
                std::cout << "Invalid option.\n";
        }
    }

    return 0;
}
