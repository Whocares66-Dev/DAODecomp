// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AriesConnection.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/CriticalSection.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;

static __forceinline int ConnectAries(unsigned short port, unsigned ip, DirtySDK::ProtoAriesRef *aries)
{
    return DirtySDK::ProtoAriesConnect(aries, "fesl.ea.com", ip, port);
}

__forceinline Fesl::AriesConnection::AriesConnection(int size)
{
    aries = DirtySDK::ProtoAriesCreate(size + 0x80);
    listener = 0;
    connectTime = 0;
    lastReceiveTime = 0;
    connected = false;
    timeoutEnabled = false;
    disconnectPending = false;
    timeout = 240000;
}

// Destroys the ProtoAries object and drops the listener; inlined into the
// deleting destructor 0x00426CF0.
Fesl::AriesConnection::~AriesConnection()
{
    DirtySDK::ProtoAriesDestroy(aries);
    aries = 0;
    listener = 0;
}

// FUNCTION: 0x00426A80
void Fesl::AriesConnection::Close()
{
    connectTime = 0;
    lastReceiveTime = 0;
    if (connected)
    {
        connected = false;
        listener->OnClosed();
    }
    DirtySDK::ProtoAriesClose(aries);
}

// FUNCTION: 0x00426AB0
void Fesl::AriesConnection::SetTimeout(unsigned value)
{
    timeoutEnabled = true;
    timeout = 240000;
    if (value > 0)
        timeout = value;
}

// FUNCTION: 0x00426AD0
void Fesl::AriesConnection::FUN_00426AD0()
{
    disconnectPending = true;
}

// FUNCTION: 0x00426AE0
int Fesl::AriesConnection::Send(const FeslAriesPacket *packet)
{
    if (!connected)
        return -205;
    return DirtySDK::ProtoAriesSend(aries, packet->type, packet->subtype, packet->payload, packet->size);
}

// FUNCTION: 0x00426B10
int Fesl::AriesConnection::Connect(EndpointAddress *__restrict address, bool secure)
{
    if (!aries)
        return -202;

    AriesConnection *__restrict state = this;
    CriticalSection &clock = DAT_00BF1DD4;
    unsigned now = clock.GetTickCount();
    DirtySDK::ProtoAriesRef *session = state->aries;
    state->connectTime = now;
    unsigned short port = static_cast<unsigned short>(address->port);
    int result = ConnectAries(port, static_cast<unsigned>(address->address), session);
    if (secure)
        DirtySDK::ProtoAriesSecure(aries, 1);
    return result;
}

// Updates the connection and dispatches received messages and timeout events.
// FUNCTION: 0x00426B80
int Fesl::AriesConnection::Update(unsigned now)
{
    if (!aries)
        return -202;
    DirtySDK::ProtoAriesUpdate(aries);

    const char *payload;
    // Initialize the wire fields before constructing the packet in place.
    unsigned storage[sizeof(FeslAriesPacket) / sizeof(unsigned)];
    storage[0] = 0;
    storage[1] = 0;
    storage[2] = 0;
    storage[3] = 0;
    reinterpret_cast<unsigned char *>(storage)[offsetof(FeslAriesPacket, encrypted)] = 0;
    FeslAriesPacket *packet = new (storage) FeslAriesPacket;
    int size = DirtySDK::ProtoAriesPeek(aries, &packet->type, &packet->subtype, &payload);
    if (size >= 0)
    {
        connectTime = 0;
        if (packet->type == 0xffffffff)
        {
            if (packet->subtype == 0xffffffff)
            {
                if (!connected)
                {
                    connected = true;
                    listener->OnConnected();
                }
            }
            else if (packet->subtype == 0xfefefefe && connected)
            {
                listener->OnClosed();
                connected = false;
            }
        }
        else if (connected)
        {
            packet->payload = payload;
            packet->size = size;
            listener->OnPacket(packet);
        }
        DirtySDK::ProtoAriesRecv(aries, &packet->type, &packet->subtype, 0, 0);
        lastReceiveTime = now;
    }
    if (connectTime && now - connectTime > 16000)
    {
        listener->OnError(-201);
        Close();
    }
    if (connected && timeoutEnabled && timeout > 0 && now - lastReceiveTime > timeout)
    {
        listener->OnError(-206);
        Close();
    }
    if (disconnectPending)
    {
        disconnectPending = false;
        listener->OnError(-206);
        Close();
    }
    return 0;
}

// FUNCTION: 0x00426CF0 Fesl::AriesConnection::`scalar deleting destructor'

// FUNCTION: 0x00426D60
Fesl::AriesConnection *FUN_00426D60(int size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");

    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::AriesConnection), 0)
                                : malloc(sizeof(Fesl::AriesConnection));
    if (memory)
        return new (memory) Fesl::AriesConnection(size);
    return 0;
}

void Fesl::AriesConnection::SetListener(FeslAriesConnectionListener *value)
{
    listener = value;
}
