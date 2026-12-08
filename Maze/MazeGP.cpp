#include "MazeGP.h"
#include "Random.h"
#include <iostream>

using namespace std;


void MazeGP::InitializePopulation()
{
	Population.clear();

	for (int i = 0; i < PopulationSize; i++)
	{
		vector<int> individual;
		for (int j = 0; j < ProgramLength; j++)
		{
			individual.push_back(randomUniform(0, max_instruction_code));
		}
		Population.push_back(individual);
	}
}


void MazeGP::Evaluation()
{
	Fitness.clear();

	for (const vector<int>& program : Population)
	{
		Fitness.push_back(objective(program));
	}
}


int MazeGP::BestIndex()
{
	int best = 0;
	for (int i = 1; i < (int)Fitness.size(); i++)
	{
		if (Fitness[i] < Fitness[best])
			best = i;
	}
	return best;
}

float MazeGP::BestFitness()
{
	return Fitness[BestIndex()];
}

int MazeGP::Selection()
{
	int Winner = randomUniform(0, PopulationSize - 1);

	for (int i = 1; i < TournamentSize; i++)
	{
		int Random = randomUniform(0, PopulationSize-1);
		if ( Fitness[Random] < Fitness[Winner] ) 
		{
			Winner = Random;
		}
	}
	return Winner;
}

std::vector<int> MazeGP::CrossOver(int parent1, int parent2)
{
	int point = randomUniform(1, ProgramLength - 1);
	vector<int> Kid;
	for (int i = 0; i < ProgramLength; i++)
	{
		if (i < point) Kid.push_back(Population[parent1][i]);
		else Kid.push_back(Population[parent2][i]);
	}


	return Kid;
}

void MazeGP::Mutate(std::vector<int>& program)
{
	
	for (int i = 0; i < ProgramLength ; i++)
	{
		if (randomUniform() < MutationRate)
		{
			program[i] = randomUniform(0, max_instruction_code);
		}
	}
}

void MazeGP::SaveBest(std::string fileName)
{
	logExecution(Population[BestIndex()], fileName);
}

void MazeGP::Run()
{
	InitializePopulation();
	Evaluation();

	for (int gen = 0; gen < MaxGeneration; gen++)
	{
		if (BestFitness() == 0) 
		{
			std::cout << "Generation: " << gen << " solved the maze" << endl;
			break;
		}
		if (gen % 10 == 0)
		{
			std::cout << "Generation: " << gen << ", best fitness: " << BestFitness() << endl;
		}


		

		vector<vector<int>> NewPopulation;
		NewPopulation.push_back(Population[BestIndex()]);
		while ((int)NewPopulation.size() <  PopulationSize)
		{
			int P1 = Selection();
			int P2 = Selection();

			vector<int> Kid = CrossOver(P1, P2);
			Mutate(Kid);
			NewPopulation.push_back(Kid);
			
		}
		Population = NewPopulation;
		Evaluation();
	}
	if(BestFitness() != 0)
	std::cout << "All generation has been finished (" << MaxGeneration << "), best fitness: " << BestFitness() << std::endl;
}
