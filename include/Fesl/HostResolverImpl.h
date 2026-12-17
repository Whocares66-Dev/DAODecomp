#pragma once

#include "Fesl/AllocatorImpl.h"
#include "Fesl/DomainPartition.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/HostResolver.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace DirtySDK
{
struct SocketLookupRec;
}

class ServiceHubImpl;

namespace Fesl
{

// Hostname lookup manager. 0x00428400 allocates 0x17C bytes. Its
// constructor at 0x00427EC0 initializes the four lookup entries.
class HostResolverImpl : public HostResolver, public IdleListener
{
  public:
    explicit HostResolverImpl(::ServiceHubImpl *hub); // 0x00427EC0
    virtual ~HostResolverImpl();
    virtual int Lookup(const char *host, int port,
                       const Callbacks &callbacks); // 0x004281D0
    virtual int LookupService(const char *name, const char *unused, const char *suffix, int port,
                              const Callbacks &callbacks); // 0x00427F60
    virtual void vf0C(int first, int second, int port,
                      const Callbacks &callbacks); // 0x004280D0
    virtual void vf10(const char *client, const char *locale, int port,
                      const Callbacks &callbacks);            // 0x00428100
    virtual void SetDefaultHost(const char *host, int port);  // 0x00428130
    virtual void SetOverrideHost(const char *host, int port); // 0x00428160
    virtual const char *GetOverrideHost() const               // folded to 0x005B2470
    {
        return overrideHost;
    }
    virtual int GetOverridePort() const // folded to 0x00423E40
    {
        return overridePort;
    }
    virtual DomainPartition *GetDomainPartition();                // 0x00428190
    virtual void SetDomainPartition(const DomainPartition &path); // 0x004281A0
    virtual void Idle(int value);                                 // 0x00428290: finishes completed lookups

    static void *operator new(size_t size)
    {
        if (!g_feslAllocator)
            printf("no FESL allocator defined\n");
        if (g_feslAllocator)
            return g_feslAllocator->vf07_Allocate(size, 0);
        return malloc(size);
    }

    // The scalar deleting destructor (0x00428380) frees through the FESL allocator.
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
    struct Entry
    {
        Callbacks callbacks;
        int port;
        DirtySDK::SocketLookupRec *lookup;

        Entry()
        {
            callbacks.Clear();
            port = 0;
            lookup = 0;
        }
    };

    int FindAvailableEntry();

    Entry entries[4];
    int count;
    ::ServiceHubImpl *hub;
    char defaultHost[64];
    char overrideHost[64];
    int defaultPort;
    int overridePort;
    DomainPartition path;
};

} // namespace Fesl
