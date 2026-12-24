# Hospital Patient Queue Simulation (Two Point Hospital)

A C++ console application simulating the *Patient Queue System* from **Two Point Hospital**, built as a *Tugas Besar* for Data Structures using **Multi Linked List (MLL)** and **FIFO Queue** with manual memory management (`new`/`delete`, no STL containers).

## Features
- **Multi-Stage Pipeline**: Patients move sequentially through *Reception* → *Diagnosis* → *Treatment*.
- **Shortest Queue Assignment**: New patients are automatically routed to the available *Reception* room with the shortest FIFO queue.
- **Patience Decay**: Patience decreases over time; patients leaving at `0` patience are removed and freed from memory.
- **Manual Memory Management**: Full node allocation and deallocation via `new` and `delete`.

## Project Structure
```text
.
├── hospital.h      # Struct definitions & function declarations
├── hospital.cpp    # MLL & FIFO queue implementations
├── main.cpp        # Menu-driven console interface
└── README.md
```

## How to Build & Run

Using `g++`:
```bash
g++ main.cpp hospital.cpp -o hospital
./hospital        # Linux / macOS
hospital.exe      # Windows
```

## Author

* **Name**: Aver Varian Hernawan
* **University**: Telkom University