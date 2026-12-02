#pragma once

#include "DirtySDK/ProtoAries.h"
#include "Fesl/FeslUnknown_0041CD10.h"

namespace Fesl
{
// 0x00426A80 and 0x00426B80 call this listener at slots 1 through 4. Slot 0 is the destructor (TransactorImpl's
// +4 table 0x00AE4834 has the adjustor thunk 0x0042F060); TransactorImpl's destructor 0x0042EFF0 restores the
// folded abstract table 0x00AE1C00.
class FeslAriesConnectionListener
{
  public:
    virtual __forceinline ~FeslAriesConnectionListener()
    {
    }
    virtual void OnConnected() = 0;
    virtual void OnClosed() = 0;
    virtual void OnError(int error) = 0;
    virtual void OnPacket(struct FeslAriesPacket *packet) = 0;
};

struct FeslAriesAddress
{
    int unk00;
    unsigned ip;
    unsigned short port;
};
struct FeslAriesPacket
{
    // The inline construction in 0x0042F420: the scalars, then the field list.
    __forceinline FeslAriesPacket() : type(0), subtype(0), payload(0), size(0), unk10(0)
    {
    }

    unsigned type;
    unsigned subtype;
    const char *payload;
    int size;
    char unk10;
    FeslUnknown_0041CD10 fields;
};

// The ProtoAries transport. Factory 0x00426D60 allocates 0x1C bytes,
// installs the vftable at 0x00AE3974, and initializes its ProtoAries object.
class FeslUnknown_00426A80
{
  public:
    explicit __forceinline FeslUnknown_00426A80(int size);
    virtual inline ~FeslUnknown_00426A80();                           // 0x00426CF0
    virtual void SetListener(FeslAriesConnectionListener *);   // 0x00837BF0
    virtual int FUN_00426B80(unsigned now);                    // 0x00426B80
    virtual int Send(const FeslAriesPacket *packet);           // 0x00426AE0
    virtual int FUN_00426B10(FeslAriesAddress *, bool secure); // 0x00426B10
    virtual void FUN_00426A80();                               // 0x00426A80
    virtual void FUN_00426AB0(unsigned timeout);               // 0x00426AB0
    virtual void FUN_00426AD0();                               // 0x00426AD0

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

typedef char FeslUnknown_00426A80Size[sizeof(FeslUnknown_00426A80) == 0x1C ? 1 : -1];
} // namespace Fesl

namespace Fesl
{
class FeslUnknown_0041F960;
}
// 0x0042F420: logs the request with the direction tag and sends it through the transport; returns Send's result.
int FUN_0042F420(Fesl::FeslUnknown_0041F960 *request, const char *direction, Fesl::FeslUnknown_00426A80 *transport);

// 0x0042F070: logs a packet with a direction tag ("->N", "<-U", ...) when the debug log is on.
void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *direction);
