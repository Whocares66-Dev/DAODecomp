#pragma once

namespace Fesl
{

class EndpointAddress;

// Abstract framework-parameters interface at 0x00AE1838. The concrete
// table at 0x00AE33B8 is installed at TitleParametersImpl + 0x1A4.
class FrameworkParameters
{
  public:
    FrameworkParameters()
    {
    }
    virtual void SetOptions(unsigned value) = 0;
    virtual unsigned GetOptions() const = 0;
    virtual void SetLookupOptions(const EndpointAddress &options) = 0;
    virtual void SetPS3SysutilCallback(bool enabled, int slot) = 0;
    virtual bool GetPS3AutoRegisterSysutilCallback() const = 0;
    virtual int GetPS3SysutilCallbackSlot() const = 0;
    virtual void SetNpIdLookupLimits(int maxLookups, int threadPriority) = 0;
    virtual int GetMaxActiveNpIdLookups() const = 0;
    virtual int GetNpIdLookupThreadPriority() = 0;
    virtual void SetMaxTelemetryEvents(int count) = 0;
    virtual int GetMaxTelemetryEvents() const = 0;
    virtual void SetPacketFragmentationSize(unsigned size) = 0;
    virtual unsigned GetPacketFragmentationSize() const = 0;
    virtual void SetMaxDefaultSimultaneousTxnCount(int count) = 0;
    virtual int GetDefaultMaxSimultaneousTransactionCount() const = 0;
    virtual void vf3C(int value) = 0;
    virtual int vf40() const = 0;
    virtual ~FrameworkParameters()
    {
    } // scalar deleting destructor at 0x0041CBB0
};

} // namespace Fesl
