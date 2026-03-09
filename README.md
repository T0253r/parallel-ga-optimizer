# Konkurs Technik Efektywnego Programowania - Algorytm Genetyczny dla Problemu Grupowania
*[Click here for the English version](#effective-programming-techniques-competition---genetic-algorithm-for-grouping-challenge)*

Projekt implementujący algorytm genetyczny (wyspowy model równoległy) służący do optymalizacji problemu grupowania (minimalizujący odległość między punktami w grupach). Stworzony w ramach uczelnianego konkursu w styczniu 2025 roku, odświeżony i przystosowany do szybkiej demonstracji.

## Struktura Katalogów
```text
.
├── CMakeLists.txt
├── include/
│   ├── Ecosystem.h
│   ├── GaussianGroupingEvaluatorFactory.h
│   ├── GeneticAlgorithm.h
│   ├── GroupingEvaluator.h
│   ├── Individual.h
│   ├── Island.h
│   ├── OptEval.h
│   ├── Optimizer.h
│   └── Point.h
└── src/
    ├── Ecosystem.cpp
    ├── GaussianGroupingEvaluatorFactory.cpp
    ├── GeneticAlgorithm.cpp
    ├── GroupingEvaluator.cpp
    ├── Individual.cpp
    ├── Island.cpp
    ├── OptEval.cpp
    ├── Optimizer.cpp
    ├── Point.cpp
    └── main.cpp
```

## Instrukcja kompilacji i uruchomienia
Projekt wykorzystuje standardowy system budowania CMake (wymagany kompilator wpierający C++20).

```bash
# Tworzenie katalogu budowania
mkdir build
cd build

# Generowanie plików budowania i kompilacja
cmake ..
cmake --build .

# Uruchomienie aplikacji
./TepKonkurs
```

## Technologie
- C++
- CMake
- Model wielowątkowy (`std::thread`, `std::mutex`, `std::condition_variable`)

---

# Effective Programming Techniques Competition - Genetic Algorithm for Grouping Challenge
A project implementing a parallel island model genetic algorithm to optimize a grouping problem (minimizing the distance between points within groups). Created as part of a university competition in January 2025, refreshed and adapted for a quick demonstration.

## Directory Structure
```text
.
├── CMakeLists.txt
├── include/     # Header files
└── src/         # Main implementation and source files
```

## Compilation and Execution Instructions
The project uses the standard CMake build system (C++20 compliant compiler required).

```bash
# Create a build directory
mkdir build
cd build

# Generate build files and compile
cmake ..
cmake --build .

# Run the application
./TepKonkurs
```

## Technologies
- C++
- CMake
- Multithreading model (`std::thread`, `std::mutex`, `std::condition_variable`)
