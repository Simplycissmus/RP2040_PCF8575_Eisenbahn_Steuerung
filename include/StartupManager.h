// include/StartupManager.h
#ifndef STARTUPMANAGER_H
#define STARTUPMANAGER_H

#include <Arduino.h>
#include "PinConfig.h"

class StartupManager {
public:
    StartupManager();
    void initialize();
    void runStartupSequence();

private:
    void initializePinsAndExpanders();
    void performStartupSequence();
};

#endif // STARTUPMANAGER_H