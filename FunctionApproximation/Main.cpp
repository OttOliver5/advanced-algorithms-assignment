#include "FunctionApproximationPSO.h"
#include <iostream>

int main()
{
    FunctionApproximationPSO pso;
    pso.loadKnownValuesFromFile("FuncAppr1.txt");
    pso.Run();
    pso.PrintBest();
    pso.SaveResult("result.txt");

    return 0;
}
