#include "EclipseGame.h"
#include "Multithreading/ScopedLock.h"
#include "gfx/GThreads.h"

// FUNCTION: 0x00401BD0
void EclipseGame::RequestExit(int exitCode)
{
    Multithreading::ScopedLock lock(&mutex90, false);
    lock.Lock(-1);
    exitCodeField = exitCode;
    exitRequested = 1;
}

// FUNCTION: 0x0054F810
bool EclipseGame::IsConsoleEnabled()
{
    return f270;
}
