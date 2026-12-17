#pragma once

#include "DirtySDK/ProtoAries.h"
#include "Fesl/FeslUnknown_0041CD10.h"
#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{
// 0x00426A80 and 0x00426B80 call this listener at slots 1 through 4. Slot 0 is the destructor (TransactorImpl's
// +4 table 0x00AE4834 has the adjustor thunk 0x0042F060); TransactorImpl's destructor 0x0042EFF0 restores the
// folded abstract table 0x00AE1C00.
class FeslAriesConnectionListener
{
  public:
    FeslAriesConnectionListener()
    {
    }
    virtual ~FeslAriesConnectionListener()
    {
    }
    virtual void OnConnected() = 0;
    virtual void OnClosed() = 0;
    virtual void OnError(int error) = 0;
    virtual void OnPacket(struct FeslAriesPacket *packet) = 0;
};

struct FeslAriesPacket
{
    // The inline construction in 0x0042F420: the scalars, then the field list.
    FeslAriesPacket() : type(0), subtype(0), payload(0), size(0), encrypted(0)
    {
    }
    FeslAriesPacket(unsigned type, unsigned subtype) : type(type), subtype(subtype), payload(0), size(0), encrypted(0)
    {
    }
    ~FeslAriesPacket()
    {
    }

    unsigned type;
    unsigned subtype;
    char *payload;
    int size;
    char encrypted;
    EndpointAddress fields;
};

// The transport interface: a destructor and three pure slots. Its table folds with the other four-slot
// interfaces into 0x00AE1A0C, which AriesConnection's deleting destructor 0x00426CF0 restores.
class AriesTransport
{
  public:
    AriesTransport();
    virtual ~AriesTransport();
    virtual void SetListener(FeslAriesConnectionListener *) = 0;
    virtual int Update(unsigned now) = 0;
    virtual int Send(const FeslAriesPacket *packet) = 0;
};

// The ProtoAries transport. Factory 0x00426D60 allocates 0x1C bytes,
// installs the vftable at 0x00AE3974, and initializes its ProtoAries object.
class AriesConnection : public AriesTransport
{
  public:
    explicit AriesConnection(int size);
    virtual inline ~AriesConnection();                       // 0x00426CF0
    virtual void SetListener(FeslAriesConnectionListener *); // 0x00837BF0
    virtual int Update(unsigned now);                        // 0x00426B80
    virtual int Send(const FeslAriesPacket *packet);         // 0x00426AE0
    virtual int Connect(EndpointAddress *, bool secure);     // 0x00426B10
    virtual void Close();                                    // 0x00426A80
    virtual void SetTimeout(unsigned timeout);               // 0x00426AB0
    virtual void FUN_00426AD0();                             // 0x00426AD0

    // The factory 0x00426D60 allocates through the FESL allocator.
    static void *operator new(size_t size)
    {
        if (!g_feslAllocator)
            printf("no FESL allocator defined\n");
        if (g_feslAllocator)
            return g_feslAllocator->vf07_Allocate(size, 0);
        return malloc(size);
    }

    // The deleting destructor (0x00426CF0) frees through the FESL allocator.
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
    FeslAriesConnectionListener *listener; // +0x04
    DirtySDK::ProtoAriesRef *aries;        // +0x08
    unsigned connectTime;                  // +0x0C
    unsigned timeout;                      // +0x10
    unsigned lastReceiveTime;              // +0x14
    bool connected;                        // +0x18
    bool timeoutEnabled;                   // +0x19
    bool disconnectPending;                // +0x1A
};
} // namespace Fesl

namespace Fesl
{
class TxnPacket;
}
// 0x0042F420: logs the request with the direction tag and sends it through the transport; returns Send's result.
int FUN_0042F420(Fesl::TxnPacket *request, const char *direction, Fesl::AriesConnection *transport);

// 0x0042F070: logs a packet with a direction tag ("->N", "<-U", ...) when the debug log is on.
void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *direction);
