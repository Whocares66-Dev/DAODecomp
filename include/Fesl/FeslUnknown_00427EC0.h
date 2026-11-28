#pragma once

#include "Fesl/DomainPartition.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/FeslUnknown_004231A0.h"
#include <string.h>

namespace DirtySDK
{
struct SocketLookupRec;
}

namespace Fesl
{

class FeslUnknown_0042F830;

// Hostname lookup manager. 0x00428400 allocates 0x17C bytes. Its
// constructor at 0x00427EC0 initializes the four lookup entries.
class FeslUnknown_00427EC0 : public FeslUnknown_004231A0, public FeslUnknown_0041D440
{
  public:
    explicit FeslUnknown_00427EC0(FeslUnknown_0042F830 *hub); // 0x00427EC0
    virtual ~FeslUnknown_00427EC0();
    virtual int Lookup(const char *host, int port,
                       const Callbacks &callbacks); // 0x004281D0
    virtual int FUN_00427F60(const char *name, int unused, const char *suffix, int port,
                             const Callbacks &callbacks); // 0x00427F60
    virtual void vf0C(int first, int second, int port,
                      const Callbacks &callbacks); // 0x004280D0
    virtual void vf10(int first, int second, int port,
                      const Callbacks &callbacks);            // 0x00428100
    virtual void SetDefaultHost(const char *host, int port);  // 0x00428130
    virtual void SetOverrideHost(const char *host, int port); // 0x00428160
    virtual const char *GetOverrideHost() const;
    virtual int GetOverridePort() const;                          // 0x00423E40
    virtual DomainPartition *GetDomainPartition();                // 0x00428190
    virtual void SetDomainPartition(const DomainPartition &path); // 0x004281A0
    virtual void vf04(int value);

  private:
    struct Entry
    {
        Callbacks callbacks;
        int port;
        DirtySDK::SocketLookupRec *lookup;

        __forceinline Entry() throw()
        {
            callbacks.Clear();
            port = 0;
            lookup = 0;
        }
    };

    __forceinline int FindAvailableEntry();

    Entry entries[4];
    int count;
    FeslUnknown_0042F830 *hub;
    char defaultHost[64];
    char overrideHost[64];
    int defaultPort;
    int overridePort;
    DomainPartition path;
};

typedef char FeslUnknown_00427EC0_size[sizeof(FeslUnknown_00427EC0) == 0x17C ? 1 : -1];

} // namespace Fesl
