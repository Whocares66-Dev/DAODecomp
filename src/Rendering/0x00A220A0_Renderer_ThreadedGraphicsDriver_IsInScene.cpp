#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A220A0
bool ::Renderer::ThreadedGraphicsDriver::IsInScene()
{
    int n = commandRing->pendingCommands;
    return (n > 0) ? (n > 0) : false;
}
