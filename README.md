# Advanced Algorithms – Semester Assignment

Three optimization problems solved in C++ with three different methods. Each problem is a separate project in one Visual Studio solution. The methods follow the lecture notes of the Advanced Algorithms course (Óbuda University, NIK) and build on the course's project templates.

| # | Problem | Method | Project |
|---|---------|--------|---------|
| 1 | Path finding in a maze | Genetic programming | `Maze` |
| 2 | Travelling salesman (open route, 64 towns) | Simulated annealing | `TravellingSalesman` |
| 3 | Function approximation (5 coefficients) | Particle swarm optimization (PSO) | `FunctionApproximation` |

The full write-up (design decisions, parameters, experiments, observations) is in [`docs/Dokumentacio.pdf`](docs/Dokumentacio.pdf) (in Hungarian).

## Build and run

1. Open `HalAlg-Beadando.sln` in Visual Studio 2022 (Desktop development with C++).
2. Set the project you want as the startup project and run it.
3. Each project reads its input file from its own folder (`Map*.txt`, `Towns.txt`, `FuncAppr1.txt`), so run it with the project folder as the working directory.

## 1. Maze – genetic programming

A robot starts in a maze and must reach the exit. The evolved individual is a program: a vector of integer instruction codes (GOTO, MOVE, LEFT, RIGHT, IF_WALL_SKIP_NEXT). Fitness is the straight-line distance of the robot's final position from the exit.

- Population 200, program length 16, tournament selection (k = 3), one-point crossover, mutation rate 1/16, 1 elite, at most 500 generations.
- Results over 100 runs per map: the exit was reached in 85 % (10×10), 98 % (15×15) and 98 % (21×21) of the runs. A run takes 0.1–0.4 s.
- The Euclidean fitness is deceptive: every failed run on the 10×10 map got stuck in the same dead end that lies close to the exit. Doubling the mutation rate raised the success rate from 85 % to 98 %.

## 2. Travelling salesman – simulated annealing

Find the shortest route through 64 towns (the route does not return to the start). Neighbour move: swap two random towns. Cooling: `T(t) = T_max · (1 − t / t_max)^α` with T_max = 50, α = 2, 100 000 iterations. The best route found is stored separately.

| Method (100 runs, 100 000 steps) | Mean length | Best |
|---|---|---|
| Stochastic hill climbing | 2021 | 1354 |
| Simulated annealing | 1248 | 939 |

The starting temperature is the most important parameter (best range 30–100). With 1 000 000 steps the mean length drops to 1041 (best 912).

## 3. Function approximation – PSO

Fit the model `f(x) = sin(a·x + b) + c·cos(d·x + e)` to 21 measured points by finding the coefficients `(a, b, c, d, e)`. The error is the sum of squared differences.

- Swarm of 40 particles, inertia 0.7, personal and global weights 1.5, at most 2000 iterations, stop below an error of 1e-6.
- 494 of 500 runs (98.8 %) reached an error below 1e-6; the median is 145 iterations (about 0.005 s per run). The 6 failed runs stalled at an error of about 2.4.

## Repository layout

```
Maze/                   maze solver (GP) + Map*.txt
TravellingSalesman/     TSP (simulated annealing, hill climbing) + Towns.txt
FunctionApproximation/  PSO + FuncAppr1.txt
docs/                   documentation (PDF)
HalAlg-Beadando.sln
```
