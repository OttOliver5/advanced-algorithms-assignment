#include "FunctionApproximationPSO.h"
#include "Random.h"
#include <iostream>
#include <fstream>
#include <cmath>
#include <cfloat>

using namespace std;

float FunctionApproximationPSO::Model(const vector<float>& coefficients, float x)
{
	return sin(coefficients[0] * x + coefficients[1]) +
		coefficients[2] * cos(coefficients[3] * x + coefficients[4]);
}

void FunctionApproximationPSO::InitializePopulation()
{
	Swarm.clear();
	GlobalBestFitness = FLT_MAX;

	for (int i = 0; i < SwarmSize; i++)
	{
		Particle particle;
		for (int d = 0; d < Dimensions; d++)
		{
			particle.Position.push_back(randomUniform(MinPosition, MaxPosition));
			particle.Velocity.push_back(randomUniform(-MaxStartVelocity, MaxStartVelocity));
		}
		particle.BestPosition = particle.Position;
		particle.Fitness = FLT_MAX;
		particle.BestFitness = FLT_MAX;
		Swarm.push_back(particle);
	}
}

void FunctionApproximationPSO::Evaluation()
{
	for (Particle& particle : Swarm)
	{
		particle.Fitness = objective(particle.Position);

		if (particle.Fitness < particle.BestFitness)
		{
			particle.BestPosition = particle.Position;
			particle.BestFitness = particle.Fitness;

			if (particle.Fitness < GlobalBestFitness)
			{
				GlobalBestPosition = particle.Position;
				GlobalBestFitness = particle.Fitness;
			}
		}
	}
}

void FunctionApproximationPSO::CalculateVelocity()
{
	for (Particle& particle : Swarm)
	{
		for (int d = 0; d < Dimensions; d++)
		{
			float rp = randomUniform();
			float rg = randomUniform();

			particle.Velocity[d] = Inertia * particle.Velocity[d]
				+ PersonalWeight * rp * (particle.BestPosition[d] - particle.Position[d])
				+ GlobalWeight * rg * (GlobalBestPosition[d] - particle.Position[d]);
		}
	}
}

void FunctionApproximationPSO::Move()
{
	for (Particle& particle : Swarm)
	{
		for (int d = 0; d < Dimensions; d++)
		{
			particle.Position[d] += particle.Velocity[d];
		}
	}
}

void FunctionApproximationPSO::Run()
{
	InitializePopulation();
	Evaluation();

	int iteration = 0;
	while (iteration < MaxIterations && GlobalBestFitness > TargetFitness)
	{
		iteration++;
		CalculateVelocity();
		Move();
		Evaluation();

		if (iteration % 100 == 0)
		{
			cout << "Iteration: " << iteration << ", best fitness: " << GlobalBestFitness << endl;
		}
	}
	cout << "Finished after " << iteration << " iterations, best fitness: " << GlobalBestFitness << endl;
}

float FunctionApproximationPSO::BestFitness()
{
	return GlobalBestFitness;
}

void FunctionApproximationPSO::PrintBest()
{
	const char names[] = { 'a', 'b', 'c', 'd', 'e' };
	cout << "f(x) = sin(a*x + b) + c*cos(d*x + e)" << endl;
	for (int d = 0; d < Dimensions; d++)
	{
		cout << "  " << names[d] << " = " << GlobalBestPosition[d] << endl;
	}
	cout << "  error = " << GlobalBestFitness << endl;
}

void FunctionApproximationPSO::SaveResult(string fileName)
{
	ofstream file(fileName);
	file << "x\tmeasured\tmodel" << endl;
	for (const ValuePair& valuepair : known_values)
	{
		file << valuepair.input << "\t" << valuepair.output << "\t"
			<< Model(GlobalBestPosition, valuepair.input) << endl;
	}
	file.close();
}
