#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

#include "EclipseGame.h"


// FUNCTION: 0x00401BD0
void EclipseGame::RequestExit(int exitCode)
{
    Multithreading::ScopedLock lock(&mutex90, false);
    lock.Lock(-1);
    exitCodeField = exitCode;
    unkCD = 1;
}
