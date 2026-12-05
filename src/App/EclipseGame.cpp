#include "EclipseGame.h"
#include "Multithreading/ScopedLock.h"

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

// FUNCTION: 0x0068CD60
int EclipseGame::IsCapturingMovie()
{
    if (captureFrameRate != 0.0f)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x006C5310
void EclipseGame::SetStartupScript(ECBase::ECString script)
{
    startupScript = script;
}

// FUNCTION: 0x006C5370
ECBase::ECString EclipseGame::GetStartupScript()
{
    return startupScript;
}
