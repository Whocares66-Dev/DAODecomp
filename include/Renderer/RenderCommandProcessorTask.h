#pragma once

#include <stddef.h>
#include <windows.h>
#undef Yield
#include <string.h>
#include "Multithreading/ThreadManager.h"
#include "Multithreading/Task.h"
#include "Renderer/GraphicsCommandRing.h"
#include "Renderer/ThreadedGraphicsDriver.h"
#include "Graphics/Texture2D.h"
#include "Graphics/SwapChain.h"
#include "Graphics/RenderTarget.h"

namespace ECMemory
{
void __cdecl Free(void *);
}

namespace Graphics
{
struct Color
{
    float r, g, b, a;
};
struct __declspec(align(16)) CommandVector
{
    float x, y, z, w;
    CommandVector() : x(0), y(0), z(0), w(1)
    {
    }
};
struct Rect
{
    unsigned x, y, z, w;
};
} // namespace Graphics

namespace Multithreading
{
void Yield();
}

namespace Renderer
{
class RenderCommandProcessorTask : public Multithreading::Task
{
  public:
    RenderCommandProcessorTask(ThreadedGraphicsDriver *threadedDriver); // 0x00A1ED30
    virtual int Execute(float unused);                                  // 0x00A1F980
    void DrainAndReset();                                               // 0x00A1ECE0
    void PlayCommand(GraphicsCommandRing *ring);                        // 0x00A1EDA0
    Graphics::GraphicsDriver *wrappedDriver;                            // +0x18
    ThreadedGraphicsDriver *threadedDriver;                             // +0x1C
};

typedef char
    RenderCommandProcessorTask_off_wrapped[offsetof(RenderCommandProcessorTask, wrappedDriver) == 0x18 ? 1 : -1];
typedef char
    RenderCommandProcessorTask_off_threaded[offsetof(RenderCommandProcessorTask, threadedDriver) == 0x1C ? 1 : -1];
typedef char RenderCommandProcessorTask_size[sizeof(RenderCommandProcessorTask) == 0x20 ? 1 : -1];
} // namespace Renderer
