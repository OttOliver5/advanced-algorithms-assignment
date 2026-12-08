#include "TravellingSalesmanSA.h"
#include "Random.h"
#include <utility>
#include <iostream>
#include <cmath>

void TravellingSalesmanSA::InitializeRandomRoute()
{
	Route = towns;
	for (int i = (int)Route.size()-1; i >= 1; i--)
	{
		int j = randomUniform(0, i);
		std::swap(Route[i], Route[j]);
	}
}

float TravellingSalesmanSA::RouteLength()
{
	return objective(Route);
}

std::vector<Town> TravellingSalesmanSA::Neighbor(const std::vector<Town>& route)
{
	std::vector<Town> result = route;
	int last = (int)result.size() - 1;

	int i = randomUniform(0, last);
	int j;
	do
	{
		j = randomUniform(0, last);
	} while (j == i);

	std::swap(result[i], result[j]);
	return result;
}

void TravellingSalesmanSA::HillClimbing()
{
	float currentLength = objective(Route);
	int lastImprovement = 0;

	for (int t = 1; t <= MaxIterations; t++)
	{
		std::vector<Town> candidate = Neighbor(Route);
		float candidateLength = objective(candidate);

		if (candidateLength < currentLength)
		{
			Route = candidate;
			currentLength = candidateLength;
			lastImprovement = t;
		}

		if (t % 10000 == 0)
		{
			std::cout << "Iteration: " << t << ", length: " << currentLength << std::endl;
		}
	}
	std::cout << "Last improvement at iteration: " << lastImprovement << std::endl;
}

void TravellingSalesmanSA::SaveRoute(std::string fileName)
{
	saveTownsToFile(fileName, Route);
}

float TravellingSalesmanSA::Temperature(int t)
{
	return StartTemperature * pow(1.0f - (float)t / MaxIterations, Alpha);
}

void TravellingSalesmanSA::SimulatedAnnealing()
{
	float currentLength = objective(Route);
	std::vector<Town> bestRoute = Route;
	float bestLength = currentLength;

	for (int t = 1; t <= MaxIterations; t++)
	{
		std::vector<Town> candidate = Neighbor(Route);
		float candidateLength = objective(candidate);
		float deltaE = candidateLength - currentLength;

		if (deltaE <= 0)
		{
			Route = candidate;
			currentLength = candidateLength;

			if (currentLength < bestLength)
			{
				bestRoute = Route;
				bestLength = currentLength;
			}
		}
		else
		{
			float T = Temperature(t);
			if (T > 0)
			{
				float P = exp(-deltaE / T);
				if (randomUniform() < P)
				{
					Route = candidate;
					currentLength = candidateLength;
				}
			}
		}

		if (t % 10000 == 0)
		{
			std::cout << "Iteration: " << t << ", temperature: " << Temperature(t)
				<< ", current: " << currentLength << ", best: " << bestLength << std::endl;
		}
	}
	Route = bestRoute;
}
