// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GThreads.h"
#include <windows.h>
#include "gfx/GTimer.h"

namespace
{
struct WaitContext
{
    GWaitable *Waitable;
    GEvent *Event;
};
} // namespace

void FUN_00417BA0(void *context);

// FUNCTION: 0x004172C0
GAcquireInterface *GWaitable::GetAcquireInterface()
{
    return GDefaultAcquireInterface::GetDefaultAcquireInterface();
}

// FUNCTION: 0x00417550
GWaitable::GWaitable(bool createHandlers) throw()
{
    SetRefCountMode(1);
    HandlerArray *h;
    if (createHandlers)
    {
        h = new HandlerArray;
    }
    else
    {
        h = 0;
    }
    pHandlers = h;
    if (h)
    {
        h->Handlers.set_size_policy(GTL::garray<HandlerStruct>::Buffer_NoClear);
    }
}

// FUNCTION: 0x004176A0
void FUN_004176A0(GWaitable *waitable)
{
    waitable->CallWaitHandlers();
}

// FUNCTION: 0x004176B0
void GWaitable::HandlerArray::Release()
{
    if (--RefCount == 0)
        delete this;
}

// FUNCTION: 0x004176F0
GWaitable::~GWaitable() throw()
{
    if (pHandlers)
        pHandlers->Release();
}

// FUNCTION: 0x00417BC0
bool GWaitable::Wait(UInt timeout)
{
    if (IsSignaled())
        return true;
    if (!timeout)
        return false;

    GEvent event(false, false);
    WaitContext context = {this, &event};
    if (!AddWaitHandler(FUN_00417BA0, &context))
        return false;
    if (IsSignaled())
    {
        RemoveWaitHandler(FUN_00417BA0, &context);
        return true;
    }

    bool result = false;
    UInt64 start = 0;
    UInt remaining = timeout;
    if (timeout != GFC_WAIT_INFINITE)
        start = GTimer::GetTicks();
    while (event.Wait(remaining))
    {
        if (IsSignaled())
        {
            result = true;
            break;
        }

        if (timeout != GFC_WAIT_INFINITE)
        {
            UInt elapsed = UInt(GTimer::GetTicks() - start);
            if (elapsed >= timeout)
                break;
            remaining = timeout - elapsed;
        }
    }

    RemoveWaitHandler(FUN_00417BA0, &context);
    return result;
}
