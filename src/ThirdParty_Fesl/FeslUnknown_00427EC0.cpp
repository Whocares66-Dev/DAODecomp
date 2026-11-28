// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-

#include "Fesl/FeslUnknown_00427EC0.h"
#include "Fesl/Allocator.h"
#include "Fesl/FeslUnknown_0042F830.h"
#include "DirtySDK/Socket.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator *DAT_00C1D9E0;

namespace Fesl
{

// FUNCTION: 0x00427EC0
FeslUnknown_00427EC0::FeslUnknown_00427EC0(FeslUnknown_0042F830 *owner)
{
    DomainPartition *target = &path;
    target->components[0][0] = 0;
    target->components[1][0] = 0;
    target->components[2][0] = 0;
    target->FUN_00422E30("");
    hub = owner;
    count = 0;
    defaultHost[0] = 0;
    overrideHost[0] = 0;
    overridePort = 0;
    defaultPort = 0;
}

// FUNCTION: 0x00427F60
int FeslUnknown_00427EC0::FUN_00427F60(const char *name, int unused, const char *suffix, int port,
                                       const Callbacks &callbacks)
{
    int storage[33];
    char *host = reinterpret_cast<char *>(storage);
    host[0] = 0;
    if (strlen(name) + strlen(suffix) + 13 < 130)
    {
        strcat(host, name);
        strcat(host, ".fesl");
        if (suffix && *suffix)
        {
            strcat(host, ".");
            strcat(host, suffix);
        }
        strcat(host, ".ea.com");
        return Lookup(host, port, callbacks);
    }
    return 0;
}

// FUNCTION: 0x004280D0
void FeslUnknown_00427EC0::vf0C(int, int, int port, const Callbacks &callbacks)
{
    if (port <= 0)
        port = overridePort;
    Lookup(overrideHost, port, callbacks);
}

// FUNCTION: 0x00428100
void FeslUnknown_00427EC0::vf10(int, int, int port, const Callbacks &callbacks)
{
    if (port <= 0)
        port = defaultPort;
    Lookup(defaultHost, port, callbacks);
}

// FUNCTION: 0x00428130
void FeslUnknown_00427EC0::SetDefaultHost(const char *host, int port)
{
    strncpy(defaultHost, host, sizeof(defaultHost));
    defaultPort = port;
}

// FUNCTION: 0x00428160
void FeslUnknown_00427EC0::SetOverrideHost(const char *host, int port)
{
    strncpy(overrideHost, host, sizeof(overrideHost));
    overridePort = port;
}

// FUNCTION: 0x00428190
DomainPartition *FeslUnknown_00427EC0::GetDomainPartition()
{
    return &path;
}

// FUNCTION: 0x004281A0
void FeslUnknown_00427EC0::SetDomainPartition(const DomainPartition &partition)
{
    path = partition;
}

__forceinline int FeslUnknown_00427EC0::FindAvailableEntry()
{
    int index = 0;
    Entry *entry = entries;
    do
    {
        if (!entry->callbacks.callback && !entry->callbacks.payload.fallback)
            return index;
        ++index;
        ++entry;
    } while (index < 4);
    return -1;
}

// FUNCTION: 0x004281D0
int FeslUnknown_00427EC0::Lookup(const char *host, int port, const Callbacks &callbacks)
{
    if (count < 4)
    {
        int index = FindAvailableEntry();
        entries[index].callbacks = callbacks;
        entries[index].port = port;
        entries[index].lookup = DirtySDK::SocketLookup(host, 10000);
        ++count;
        if (count == 1)
        {
            FeslUnknown_0041D440 *listener = this;
            FeslUnknown_0042F830 *owner = hub;
            int i = 0;
            FeslUnknown_0041D440 **slot = reinterpret_cast<FeslUnknown_0041D440 **>(owner->unk08);
            for (; i < 16; ++i, ++slot)
            {
                if (!*slot)
                {
                    *reinterpret_cast<FeslUnknown_0041D440 **>(owner->unk08 + i * sizeof(FeslUnknown_0041D440 *)) =
                        listener;
                    break;
                }
            }
        }
        return 0;
    }
    return -1;
}

// Unregisters the listener base from the hub while lookups are outstanding;
// inlined into the deleting destructor 0x00428380.
struct FUN_0041E300
{
    void Remove(int value); // 0x0041E300
};
FeslUnknown_00427EC0::~FeslUnknown_00427EC0()
{
    if (count > 0)
        reinterpret_cast<FUN_0041E300 *>(hub)->Remove((int)static_cast<FeslUnknown_0041D440 *>(this));
}

} // namespace Fesl

// Creates the hostname lookup manager for the service hub.
// FUNCTION: 0x00428400
Fesl::FeslUnknown_00427EC0 *FUN_00428400(Fesl::FeslUnknown_0042F830 *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::FeslUnknown_00427EC0), 0)
                                : malloc(sizeof(Fesl::FeslUnknown_00427EC0));
    return memory ? new (memory) Fesl::FeslUnknown_00427EC0(hub) : 0;
}
