#include "MazeGP.h"
#include <iostream>

int main()
{
    MazeGP gp;
    gp.loadMapFromFile("Map_21x21.txt");
    gp.Run();
    gp.SaveBest("Best_Log.txt");

    
}
