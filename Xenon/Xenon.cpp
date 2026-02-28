#include "BoberEngine.h"
#include "XenonLevel.h"
#include "SpaceShip.h"

int main()
{
    XenonLevel myLevel;

    SpaceShip ship;
    myLevel.addActor(&ship);

    BoberEngine engine;
    engine.setCurrentLevel(&myLevel);

    engine.startGame();
    engine.shutDown();

    return 0;
}
