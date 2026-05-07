# 🚀 Digital Logic Circuit Simulator

A professional C++ application for designing, simulating, and testing digital electronic circuits. This project uses advanced Data Structures and Algorithms (DSA) concepts such as Directed Graphs, Topological Sorting, and Expression Parsing to simulate real-world hardware behavior.

---

## 📌 Features

- **Logic Gate Simulation**: Supports AND, OR, NOT, XOR, NAND, NOR, and XNOR gates.
- **Boolean Expression Parser**: Automatically builds circuits from text-based expressions (e.g., `(A AND B) OR C`).
- **Signal Propagation**: Uses **Kahn's Algorithm** (Topological Sort) to ensure signals flow correctly through multi-level circuits.
- **Truth Table Generator**: Automatically generates complete truth tables for any circuit configuration.
- **Circuit Validation**: Detects invalid connections, floating inputs, and cyclic dependencies (using DFS).

---

## 💻 How to Run

### 1. Prerequisites
- A C++ compiler (e.g., `g++` or `clang++`).
- Terminal access (PowerShell, Command Prompt, or Bash).

### 2. Compilation
If you have `g++` installed, run the following command in the project root directory:

```bash
g++ -std=c++14 -Iinclude src/*.cpp -o DigitalLogicSimulator.exe
```

### 3. Execution
Run the compiled binary:

```bash
./DigitalLogicSimulator.exe
```

---

## 🎮 Usage Guide

Once the simulator is running, use the menu to interact with it:

### ⚡ Option 3: Load Boolean Expression (Recommended)
Type a logic expression to instantly build a circuit.
- **Valid Keywords**: `AND`, `OR`, `NOT`, `XOR`, `NAND`, `NOR`, `XNOR`
- **Valid Symbols**: `&` (AND), `|` (OR), `!` (NOT), `^` (XOR)
- **Example**: `(A AND B) XOR (C OR D)`

### 📊 Option 5: Generate Truth Table
After loading an expression or building a circuit manually, select this to see all possible input/output combinations.

### 🧪 Option 4: Run Simulation
Manually provide values (0 or 1) for each input pin to see the real-time state of every gate in the circuit.

---

## 📂 Project Structure

- `include/`: Header files defining the core logic.
- `src/`: Implementation of gates, circuit logic, and the expression parser.
- `DigitalLogicSimulator.exe`: The pre-compiled executable.

---

## 🧠 DSA Concepts Implemented

This project is a practical application of several advanced Data Structures and Algorithms:

1.  **Directed Graphs**: The entire circuit is modeled as a graph where `Gates` are vertices and `Wires` are directed edges.
2.  **Topological Sorting (Kahn’s Algorithm)**: Essential for simulating combinational logic. It ensures that a gate is only evaluated after all its input signals are computed.
3.  **Depth-First Search (DFS)**: Used for robust **Cycle Detection**. If a user creates a feedback loop, the DFS algorithm identifies it to prevent infinite loops during simulation.
4.  **Shunting-Yard Algorithm**: A stack-based method used to parse infix Boolean expressions (like `A AND B`) into an evaluation-ready format.
5.  **Stacks**: Utilized during expression parsing for both operator precedence management and operand tracking.
6.  **Hash Maps (std::map)**: Used for O(log n) lookup of gates by their unique string IDs.

---

## 🚀 Potential DSA Enhancements (Roadmap)

If you're looking to expand the project's complexity, here are some DSA-focused suggestions:

-   **Expression Trees**: Instead of direct evaluation, convert Boolean expressions into a binary expression tree for optimization and simplification.
-   **Karnaugh Map Minimizer**: Use the **Quine-McCluskey algorithm** to automatically simplify Boolean expressions before building the circuit.
-   **Disjoint Set Union (DSU)**: Optimize connectivity checks and floating input detection.
-   **Priority Queues**: Implement a discrete-event simulator where signals have propagation delays.
