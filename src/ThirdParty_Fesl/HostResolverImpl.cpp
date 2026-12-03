// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-

#include "Fesl/HostResolverImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "ServiceHubImpl.h"
#include "DirtySDK/Socket.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/DebugImpl.h"
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/RankingService.h"
#include "Fesl/TheaterService.h"
#include "DirtySDK/SocketLookup.h"
extern Fesl::Debug *DAT_00C1D9E8;

extern Fesl::AllocatorImpl *DAT_00C1D9E0;

namespace Fesl
{

// FUNCTION: 0x00427EC0
HostResolverImpl::HostResolverImpl(ServiceHubImpl *owner)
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
int HostResolverImpl::FUN_00427F60(const char *name, int unused, const char *suffix, int port,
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
void HostResolverImpl::vf0C(int, int, int port, const Callbacks &callbacks)
{
    if (port <= 0)
        port = overridePort;
    Lookup(overrideHost, port, callbacks);
}

// FUNCTION: 0x00428100
void HostResolverImpl::vf10(int, int, int port, const Callbacks &callbacks)
{
    if (port <= 0)
        port = defaultPort;
    Lookup(defaultHost, port, callbacks);
}

// FUNCTION: 0x00428130
void HostResolverImpl::SetDefaultHost(const char *host, int port)
{
    strncpy(defaultHost, host, sizeof(defaultHost));
    defaultPort = port;
}

// FUNCTION: 0x00428160
void HostResolverImpl::SetOverrideHost(const char *host, int port)
{
    strncpy(overrideHost, host, sizeof(overrideHost));
    overridePort = port;
}

// FUNCTION: 0x00428190
DomainPartition *HostResolverImpl::GetDomainPartition()
{
    return &path;
}

// FUNCTION: 0x004281A0
void HostResolverImpl::SetDomainPartition(const DomainPartition &partition)
{
    path = partition;
}

__forceinline int HostResolverImpl::FindAvailableEntry()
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
int HostResolverImpl::Lookup(const char *host, int port, const Callbacks &callbacks)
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
            hub->AddListener(this);
        }
        return 0;
    }
    return -1;
}

// Unregisters the listener base from the hub while lookups are outstanding.
// FUNCTION: 0x00428380 Fesl::HostResolverImpl::`scalar deleting destructor'
// FUNCTION: 0x004231A0 Fesl::HostResolver::`scalar deleting destructor'
__forceinline HostResolverImpl::~HostResolverImpl()
{
    if (count > 0)
        hub->RemoveListener(this);
}

} // namespace Fesl

// Finishes completed hostname lookups: reports each result and frees the slot.
// FUNCTION: 0x00428290
void Fesl::HostResolverImpl::Idle(int)
{
    for (int i = 0; i < 4; ++i)
    {
        Entry &entry = entries[i];
        if ((entry.callbacks.callback || entry.callbacks.payload.fallback) && entry.lookup &&
            entry.lookup->done(entry.lookup))
        {
            --count;
            if (count < 1)
                hub->RemoveListener(this);
            unsigned address = entry.lookup->address;
            int port = entry.port;
            if (entry.callbacks.callback)
                entry.callbacks.callback(&entry.callbacks, port, address);
            else if (entry.callbacks.payload.fallback)
                entry.callbacks.payload.fallback(port, address);
            Fesl::Debug *logger = DAT_00C1D9E8;
            logger->Printf(0x100, "name: %s,port: %d,address: %d\n", entry.lookup->name, entry.port,
                           entry.lookup->address);
            entry.lookup->release(entry.lookup);
            entry.callbacks.Clear();
            entry.port = 0;
            entry.lookup = 0;
        }
    }
}

// Creates the hostname lookup manager for the service hub.
// FUNCTION: 0x00428400
Fesl::HostResolverImpl *FUN_00428400(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::HostResolverImpl), 0)
                                : malloc(sizeof(Fesl::HostResolverImpl));
    return memory ? new (memory) Fesl::HostResolverImpl(hub) : 0;
}
