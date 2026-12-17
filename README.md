# Exact String Matching on Arabic and English Text

## 1. Project Overview

This project studies exact string matching algorithms on Arabic and English text.

It investigates whether the performance of string matching algorithms changes when processing UTF-8 bytes compared with Unicode code points.

## 2. Algorithms

The project implements and evaluates:

- Naive String Matching
- Knuth-Morris-Pratt (KMP)
- Boyer-Moore-Horspool (BMH)
- Aho-Corasick
- C++ Standard Library Baseline

## 3. Text Representations

Two representations are considered:

- UTF-8 Bytes
- Unicode Code Points

## 4. Project Structure

````text
Arabic-String-Matching/
│
├── data/
│   ├── arabic.txt
│   └── english.txt
│
├── src/
│   ├── naive.cpp
│   ├── kmp.cpp
│   ├── bmh.cpp
│   ├── unicode.cpp
│   ├── aho_corasick.cpp
│   ├── library_baseline.cpp
│   └── benchmark.cpp
│
├── results/
│   └── benchmark_results.csv
│
├── plots/
│   ├── plot_results.py
│   └── generated plots
│
└── README.md

## 5. Requirements

- C++17 compiler
- Python 3
- Pandas
- Matplotlib

## 6. Compilation and Execution

### Aho-Corasick

```bash
g++ -std=c++17 -O2 src/aho_corasick.cpp -o aho
./aho
````

### Library Baseline

```bash
g++ -std=c++17 -O2 src/library_baseline.cpp -o baseline
./baseline
```

### Benchmark

```bash
g++ -std=c++17 -O2 src/benchmark.cpp -o benchmark
./benchmark
```

### Generate Plots

```bash
pip install pandas matplotlib
python plots/plot_results.py
```

## 7. Experimental Results

The benchmark compares execution time and character comparisons across different algorithms, languages, and text representations.

The results are preliminary because the experiments use small manually prepared text samples.

## 8. Limitations

- The datasets are small and manually prepared.
- The experiments do not represent large-scale real-world text.
- The benchmark does not include a complete statistical significance analysis.
- Aho-Corasick is evaluated separately for multiple-pattern matching.

## 9. Conclusion

The experiments demonstrate that text representation can affect the behavior of string matching algorithms.

The results also show that fewer comparisons do not necessarily mean lower execution time.

Larger datasets and additional experiments are required to draw general conclusions.
