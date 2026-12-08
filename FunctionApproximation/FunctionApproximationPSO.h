#pragma once
#include "FunctionApproximation.h"
#include <vector>
#include <string>

class Particle
{
public:
	std::vector<float> Position;
	std::vector<float> Velocity;
	std::vector<float> BestPosition;
	float Fitness;
	float BestFitness;
};

class FunctionApproximationPSO : public FunctionApproximation
{
	int SwarmSize = 40;
	int Dimensions = 5;
	int MaxIterations = 2000;
	float Inertia = 0.7f;
	float PersonalWeight = 1.5f;
	float GlobalWeight = 1.5f;
	float MinPosition = -10.0f;
	float MaxPosition = 10.0f;
	float MaxStartVelocity = 1.0f;
	float TargetFitness = 1e-6f;

	std::vector<Particle> Swarm;
	std::vector<float> GlobalBestPosition;
	float GlobalBestFitness;

	float Model(const std::vector<float>& coefficients, float x);

public:
	void InitializePopulation();
	void Evaluation();
	void CalculateVelocity();
	void Move();
	void Run();
	float BestFitness();
	void PrintBest();
	void SaveResult(std::string fileName);
};
