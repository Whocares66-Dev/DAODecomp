#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A21FF0
void ::Renderer::ThreadedGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    wrappedDriver->SetTextureLoadSize(width, height);
}
