#pragma once
#include "PathFinding.h"
#include <vector>

class MazeGP : public PathFindingProgrammingProblem
{
	
	int PopulationSize = 200;
	int ProgramLength = 16;
	int TournamentSize = 3;	
	float MutationRate = 1.0f / ProgramLength;
	int MaxGeneration = 500;

	std::vector<std::vector<int>> Population;
	std::vector<float> Fitness;

public:
	void InitializePopulation();
	void Evaluation();
	int BestIndex();
	float BestFitness();
	int Selection();
	std::vector<int> CrossOver(int parent1, int parent2);
	void Mutate(std::vector<int>& program);
	void SaveBest(std::string fileName);
	void Run();
};
