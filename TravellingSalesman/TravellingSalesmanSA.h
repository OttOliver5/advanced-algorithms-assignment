#pragma once
#include "TravellingSalesman.h"



class TravellingSalesmanSA :
    public TravellingSalesmanProblem
{
    std::vector<Town> Route;
    int MaxIterations = 100000;
    float StartTemperature = 50.0f;
    float Alpha = 2.0f;
public:
    void InitializeRandomRoute();
    float RouteLength();
    std::vector<Town> Neighbor(const std::vector<Town>& route);
    void HillClimbing();
    void SaveRoute(std::string fileName);
    float Temperature(int t);
    void SimulatedAnnealing();
    
};

