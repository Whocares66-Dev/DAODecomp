#include "Renderer/ThreadedGraphicsDriver.h"

// FUNCTION: 0x00A22070
void* ::Renderer::ThreadedGraphicsDriver::CreateFontGlyphBatch(int a, int b, int c, int d)
{
    return wrappedDriver->CreateFontGlyphBatch(a, b, c, d);
}
