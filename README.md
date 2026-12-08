# Distributed Matrix Multiplication Using MPI

## 1. Project Overview

This project implements distributed matrix multiplication using MPI (Message Passing Interface) in C.

The program divides matrix calculations among multiple processes to perform multiplication efficiently.

## 2. Technologies Used

- C Programming Language
- MPI (Message Passing Interface)
- Visual Studio Code

## 3. Project Features

- Distributed matrix multiplication
- Multiple MPI processes
- Parallel computation
- Matrix block distribution
- Combining partial results

## 4. Compilation

Compile the program using:

```bash
mpicc matrix.c -o matrix
```

## 5. Execution

Run the program using:

```bash
mpirun -np 4 ./matrix
```

## 6. Output

The program executes matrix multiplication using MPI processes and displays the first 10x10 elements of the resulting matrix.

## 7. Source Code

The source code is available in `matrix.c`.

## 8. Submitted by

Shrutidhara Tasa
B.Tech CSE
