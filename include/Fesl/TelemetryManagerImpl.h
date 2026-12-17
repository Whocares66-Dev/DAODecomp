#pragma once

#include "DirtySDK/TelemApi.h"
#include "Fesl/FeslUnknown_0041CC30.h"
#include "Fesl/FeslUnknown_0041CC70.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

class ServiceHubImpl;

namespace Fesl
{
class TxnPacket;

// 0x00429B90 allocates 0x1C bytes. 0x00428A90 installs vftables
// 0x00AE1C50, 0x00AE1C48 and 0x00AE1C14 at +0, +4 and +8.
class TelemetryManagerImpl : public ManagerBase, public IdleListener, public ConnectionLifecycleListener
{
  public:
    explicit TelemetryManagerImpl(::ServiceHubImpl *hub);           // 0x00428A90
    virtual ~TelemetryManagerImpl();                                // 0x0041E4B0, scalar deleting 0x004236A0
    virtual int SubmitEvent(int type, int value, const char *text); // 0x0041E560
    virtual void SetEnabled(char enabled);                          // 0x0041E530
    virtual int GetState() const                                    // folded to 0x0096BDF0
    {
        return state;
    }

    virtual void Idle(int unused); // 0x0041E520
    virtual void vf04();           // 0x0041E670
    // The state listener's slots (+8 base); the empty ones fold to 0x00455850 (ret 4) and 0x005BDCF0 (ret).
    virtual void vf08(int)
    {
    }
    virtual void vf0C()
    {
    }
    virtual void vf10(); // 0x0042D3B0
    virtual void vf14()
    {
    }
    virtual void vf18(); // 0x0042EC30
    virtual void vf1C()
    {
    }
    virtual void vf20(unsigned)
    {
    }
    virtual int vf24() // folded to 0x007B51E0
    {
        return connectionState;
    }
    virtual int vf28() // folded to 0x004137B0
    {
        return 0;
    }
    virtual int vf2C() // folded to 0x0053CC40
    {
        return lastError;
    }
    virtual int vf30() // folded to 0x004137B0
    {
        return 0;
    }

    // 0x004236F0: the reply to the telemetry token request vf10 sends.
    void HandleGetTelemetryTokenResponse(TxnPacket *response, int unused);
    // 0x0041E6A0: reports the connection mode (modes 0 and 1) and the session locale.
    void FUN_0041E6A0();
    int SubmitIntEvent(int type, int key, int value);      // 0x0041E5B0
    void SubmitFloatEvent(int type, int key, float value); // 0x0041E610
    void ReportSystemInfo();                               // 0x00423840

    static void *operator new(size_t size)
    {
        if (!g_feslAllocator)
            printf("no FESL allocator defined\n");
        if (g_feslAllocator)
            return g_feslAllocator->vf07_Allocate(size, 0);
        return malloc(size);
    }

    // The scalar deleting destructor (0x004236A0) frees through the FESL allocator.
    static void operator delete(void *memory)
    {
        if (!g_feslAllocator)
            printf("no FESL allocator defined\n");
        if (g_feslAllocator)
            g_feslAllocator->vf08_Free(memory, 0);
        else
            free(memory);
    }

  private:
    DirtySDK::TelemApiRef *telemetry;
    int connectionState;
    int lastError;
    int state;
};

} // namespace Fesl

int SubmitTelemetryIntEvent(int type, int key, int value); // 0x0041E7E0: reports a telemetry event
