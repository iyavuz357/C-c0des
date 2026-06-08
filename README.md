# CS 102 Fall 2024 — Programming Assignments

C programming assignments for the CS 102 course. Each assignment targets a specific algorithmic concept.

**Author:** Ismail Yavuz  
**Language:** C (C99)

---

## Assignments

### PA1 — K-Means Clustering
Implements the K-means clustering algorithm for 2D points with 3 clusters.
- Euclidean distance calculation between points and cluster centroids
- Iterative centroid update until convergence (epsilon threshold)
- Points are reassigned to the nearest cluster each iteration

**Compile & run:**
```bash
gcc Ismail_Yavuz_PA1.c -o pa1 -lm && ./pa1
```

---

### PA2 — File I/O
Reads data from an `input.txt` file using standard C file operations.
- Opens, reads, and closes a file safely
- Basic error handling for missing files

**Compile & run:**
```bash
gcc Ismail_Yavuz_PA2.c -o pa2 && ./pa2
```

---

### PA3 — Polynomial Parser
Parses multivariate polynomial expressions (with `x` and `y` variables) from a text file.
- Tokenizes monomials with coefficients and exponents
- Handles signs, whitespace, and implicit coefficients/exponents
- Reads from `polynomials.txt`

**Compile & run:**
```bash
gcc Ismail_Yavuz_PA3.c -o pa3 -lm && ./pa3
```

---

### PA4 — Logic Circuit Module Evaluator
Evaluates a system of named logical modules read from a file.
- Modules have names, descriptions, and integer values
- Dependency-aware evaluation (lazy calculation)
- Parses structured module definitions from input

**Compile & run:**
```bash
gcc Ismail_Yavuz_PA4.c -o pa4 && ./pa4
```

---

### PA5 — Bigram-Based Language Identification
Identifies the language of an unknown text file by comparing bigram frequency profiles.
- Builds 27×27 bigram frequency tables (26 letters + space)
- Computes cosine similarity between frequency vectors
- Reads reference language files and classifies an unknown sample

**Compile & run:**
```bash
gcc Ismail_Yavuz_PA5.c -o pa5 -lm && ./pa5
```

**Input files:** `language_1.txt` through `language_5.txt`, `language_x.txt` (unknown)

---

### PA6 — Digital Logic Gate Simulator
Simulates a digital circuit with logic gates and flip-flops over multiple clock cycles.
- Gate types: `INPUT`, `OUTPUT`, `AND`, `OR`, `NOT`, `FLIPFLOP`
- Recursive gate evaluation with cycle detection
- Reads circuit topology and input vectors from `circuit.txt`

**Compile & run:**
```bash
gcc Ismail_Yavuz_PA6.c -o pa6 && ./pa6
```

**Input file:** `circuit.txt`

---

### PA7 — Connected Components Labeling
Labels connected regions in binary grids and PPM images.
- Flood-fill based connected component labeling
- Supports both text grid input/output and PPM image format
- Assigns distinct colors to each labeled region in the PPM output
- Reads from `input.txt` (text grid) and a PPM file

**Compile & run:**
```bash
gcc Ismail_Yavuz_PA7.c -o pa7 && ./pa7
```

---

## Input Files

| File | Used by |
|------|---------|
| `input.txt` | PA2, PA7 |
| `polynomials.txt` | PA3 |
| `circuit.txt` | PA6 |
| `language_*.txt` | PA5 |
| `values.txt`, `evaluations.txt` | PA4 |
