#pragma once

#include "Fesl/FrameworkParameters.h"
#include "Fesl/FeslUnknown_0041CD10.h"

namespace Fesl
{

// Embedded at TitleParametersImpl +0x1A4. Vftable 0x00AE33B8.
class FrameworkParametersImpl : public FrameworkParameters
{
  public:
    virtual void SetOptions(unsigned value);                          // 0x00837BF0 (folded)
    virtual unsigned GetOptions() const;                              // 0x00A222A0 (folded)
    virtual void SetLookupOptions(const FeslUnknown_0041CD10 &other); // 0x0041EB00
    virtual void SetPS3SysutilCallback(bool enabled, int slot);       // 0x0041EAE0
    virtual bool vf10() const;                                        // 0x00423EA0
    virtual int GetPS3SysutilCallbackSlot() const;                    // 0x007B51E0 (folded)
    virtual void SetNpIdLookupLimits(int maxLookups,
                                     int threadPriority); // 0x00423EB0
    virtual int vf1C() const;
    virtual void *vf20();
    virtual void SetMaxTelemetryEvents(int value);           // 0x00423EE0 (folded)
    virtual int GetMaxTelemetryEvents() const;               // 0x0041F050 (folded)
    virtual void SetPacketFragmentationSize(unsigned value); // 0x00423ED0 (folded)
    virtual unsigned GetPacketFragmentationSize() const;
    virtual void SetMaxDefaultSimultaneousTxnCount(int value); // 0x00423EF0
    virtual int GetMaxDefaultSimultaneousTxnCount() const;     // 0x0041F060 (folded)
    virtual void vf3C(int value);                              // 0x004F25A0 (folded)
    virtual int vf40() const;
    virtual ~FrameworkParametersImpl(); // 0x00423F00 (scalar deleting)

    void Dump() const; // 0x0041EB20

  private:
    unsigned options;
    int ps3SysutilCallbackSlot;
    int packetFragmentationSize;
    int maxTelemetryEvents;
    int maxDefaultSimultaneousTxnCount;
    int unk18;
    bool ps3AutoRegisterSysutilCallback;
    FeslUnknown_0041CD10 lookup;
    int maxActiveNpIdLookups;
    int npIdLookupThreadPriority;
};

typedef char FrameworkParameters_size[sizeof(FrameworkParametersImpl) == 0x34 ? 1 : -1];

} // namespace Fesl
