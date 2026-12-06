#pragma once

#include "Fesl/FrameworkParameters.h"
#include "Fesl/FeslUnknown_0041CD10.h"

namespace Fesl
{

// Embedded at TitleParametersImpl +0x1A4. Vftable 0x00AE33B8.
class FrameworkParametersImpl : public FrameworkParameters
{
  public:
    FrameworkParametersImpl()
    {
    }
    virtual void SetOptions(unsigned value) // 0x00837BF0 (folded)
    {
        options = value;
    }
    virtual unsigned GetOptions() const // 0x00A222A0 (folded)
    {
        return options;
    }
    virtual void SetLookupOptions(const EndpointAddress &other); // 0x0041EB00
    virtual void SetPS3SysutilCallback(bool enabled, int slot);  // 0x0041EAE0
    virtual bool vf10() const;                                   // 0x00423EA0
    virtual int GetPS3SysutilCallbackSlot() const                // 0x007B51E0 (folded)
    {
        return ps3SysutilCallbackSlot;
    }
    virtual void SetNpIdLookupLimits(int maxLookups,
                                     int threadPriority); // 0x00423EB0
    virtual int vf1C() const
    {
        return maxActiveNpIdLookups;
    }
    virtual int vf20() // the NpId lookup thread priority
    {
        return npIdLookupThreadPriority;
    }
    virtual void SetMaxTelemetryEvents(int value) // 0x00423EE0 (folded)
    {
        maxTelemetryEvents = value;
    }
    virtual int GetMaxTelemetryEvents() const // 0x0041F050 (folded)
    {
        return maxTelemetryEvents;
    }
    virtual void SetPacketFragmentationSize(unsigned value) // 0x00423ED0 (folded)
    {
        packetFragmentationSize = value;
    }
    virtual unsigned GetPacketFragmentationSize() const
    {
        return packetFragmentationSize;
    }
    virtual void SetMaxDefaultSimultaneousTxnCount(int value) // 0x00423EF0
    {
        maxDefaultSimultaneousTxnCount = value;
    }
    virtual int GetMaxDefaultSimultaneousTxnCount() const // 0x0041F060 (folded)
    {
        return maxDefaultSimultaneousTxnCount;
    }
    virtual void vf3C(int value) // 0x004F25A0 (folded)
    {
        param18 = value;
    }
    virtual int vf40() const
    {
        return param18;
    }

    void Dump() const; // 0x0041EB20

  private:
    unsigned options;
    int ps3SysutilCallbackSlot;
    int packetFragmentationSize;
    int maxTelemetryEvents;
    int maxDefaultSimultaneousTxnCount;
    int param18;
    bool ps3AutoRegisterSysutilCallback;

  public:
    EndpointAddress lookup; // +0x20: its +4 is the local address the sockets bind to (0x00435AA0)

  private:
    int maxActiveNpIdLookups;
    int npIdLookupThreadPriority;
};

typedef char FrameworkParameters_size[sizeof(FrameworkParametersImpl) == 0x34 ? 1 : -1];

} // namespace Fesl
