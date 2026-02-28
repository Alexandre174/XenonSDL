#pragma once

class Level;

class BoberEngine
{
public:
    void setCurrentLevel(Level* level);
    void startGame();
    void shutDown();
    void stopGame() { isRunning = false; }

private:
    bool isRunning = false;
    Level* currentLevel = nullptr;
};
