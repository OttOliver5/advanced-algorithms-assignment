#include "TravellingSalesmanSA.h"
#include <iostream>

int main()
{
    TravellingSalesmanSA sa;
    
    sa.loadTownsFromFile("Towns.txt");
    sa.InitializeRandomRoute();
    std::cout << "Route length: " << sa.RouteLength() << " ." << std::endl;
    sa.HillClimbing();
    std::cout << "Hill climbing result: " << sa.RouteLength() << std::endl;
    sa.SaveRoute("route_hc.txt");

    sa.InitializeRandomRoute();
    std::cout << "Route length: " << sa.RouteLength() << std::endl;
    sa.SimulatedAnnealing();
    std::cout << "Simulated annealing result: " << sa.RouteLength() << std::endl;
    sa.SaveRoute("route_sa.txt");


}
