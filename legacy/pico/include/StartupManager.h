// include/StartupManager.h
#ifndef STARTUPMANAGER_H
#define STARTUPMANAGER_H

#include <Arduino.h>
#include "PinConfig.h"

class StartupManager {
public:
    StartupManager();
    void startSequence();  // Nur noch diese eine öffentliche Methode

private:
    // Keine privaten Methoden mehr nötig, alles in startSequence()
};

#endif // STARTUPMANAGER_H
