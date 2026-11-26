#include "CNetLayer.h"
#include <winsock2.h>
#include "CNetLayerBufferPool.h"  // verified class header (tools/adopt.py)
#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)
#include "CNetLayerPlayerInfo.h"  // verified class header (tools/adopt.py)
#include "CNetLayerWindow.h"
#define DAOH_NOUNION
#define DAOH_HAS_CNetLayerPlayerInfo
#define DAOH_HAS_CNetLayerWindow
#include "ECBase/ECString.h"
#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "CNetLayerSessionListEntry.h"  // verified class header (tools/adopt.py)
#define DAOH_NOUNION_PAD
#include <CNetLayerInternal.h>
#include <ECBase/ECString.h>
#pragma inline_depth(0)
#include "INetLayer.h"  // verified class header (tools/adopt.py)
#include "Stub.h"
#include "CNetLayerInternal.h"
#include "CNetLayerSessionInfo.h"

struct CNetLayerSessionListEntry;

extern unsigned short DAT_00B58EA8;

struct SessionNameAssignment {
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};

class StringTemporary {
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
    void FUN_004C4140(const char* text);
    void FUN_004C0DB0();
public:
    __forceinline StringTemporary(const char* text) { FUN_004C4140(text); }
    __forceinline ~StringTemporary() { FUN_004C0DB0(); }
    __forceinline ECBase::ECString* value() { return reinterpret_cast<ECBase::ECString*>(storage); }
};

extern int DAT_00B58E00;

unsigned long FUN_0041E870();

typedef unsigned long DWORD;

extern "C" DWORD __stdcall GetTickCount(void);

extern int DAT_00b58df4;

extern int DAT_00B58DF4;

DWORD FUN_0041E870();

__declspec(noinline) int CNetLayer::FindActiveConnection(int id, int* outIndex)
{
    unsigned int i = 0;
    int* p = (int*)((char*)this + 0x18 + 4);
    do {
        if (p[-1] == 1 && *p == id) {
            *outIndex = i;
            return 1;
        }
        i++;
        p = (int*)((char*)p + 0x950);
    } while (i < 4);
    return 0;
}

extern int DAT_00B58E2C;

class CNetLayerInternal;

extern unsigned int DAT_00B58E10;

extern unsigned int DAT_00B58E14;

extern unsigned int DAT_00B58E08;

extern ECBase::ECString g_emptyString;

extern void* DAT_00C4BE6C;

extern unsigned int DAT_00C4BE80;

struct HostWindow {
    int pad0[6];
    int active;
    int pad1;
    unsigned int endpointId;
};

__forceinline INetLayer::~INetLayer() {}


// From src/Network/0x00A32E90_CNetLayer_Initialize.cpp
// FUNCTION: 0x00A32E90
int CNetLayer::Initialize(void* owner)
{
    if (initialized == 1)
        return 0;
    hostConnected = 0;
    windowState1 = 0;
    windowState2 = 0;
    this->owner = owner;
    hostWindowIndex = -1;
    sessionOpen = 0;
    maxPlayers = 0;
    sessionListingActive = 0;
    lastEndpointPurgeTick = 0;
    internal = new CNetLayerInternal(owner);
    bufferPool = new CNetLayerBufferPool();
    CNetLayerPlayerInfo* p = players;
    CNetLayerWindow* w = windows;
    int count = 4;
    do {
        w->Reset(this);
        p->Clear();
        w = (CNetLayerWindow*)((char*)w + 0x950);
        ++p;
    } while (--count != 0);
    int result = 1;
    highestWindowIndex = 0;
    initialized = result;
    sessionListingActive = 0;
    sessionListingMode = 0;
    listingValue = 0;
    lastKeepAliveTick = 0;
    lastListingPollTick = 0;
    lastEndpointPurgeTick = 0;
    sessionEntries = 0;
    pageMarkLimit[0] = 0;
    pageMarkLimit[1] = 0;
    pageMarkLimit[2] = 0;
    pageMarkLimit[3] = 0;
    sessionEntryCount = 0;
    joinInProgress = 0;
    joinArg = 0;
    joinResultReady = 0;
    joinResult = 0;
    joinStatus = 0;
    field431e8 = 0;
    joinEndpointId = 0;
    joinDeadlineTick = 0;
    resolvingHost = 0;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = 0;
    windowState1 = 0;
    windowState2 = 0;
    startMenuReturnArgument = 0;
    favoriteHostCount = 0;
    favoriteHosts = 0;
    historyHostCount = 0;
    historyHosts = 0;
    buddyHostCount = 0;
    buddyHosts = 0;
    field43240 = 0;
    field43244 = -1;
    anyWindowHasQueuedOutgoing = 0;
    return result;
}

// From src/Network/0x00A330A0_CNetLayer_ReceiveDatagram.cpp
// FUNCTION: 0x00A330A0
int CNetLayer::ReceiveDatagram(int kind, int socket, int unused, int consume)
{
    if (initialized == 1)
        return internal->ReceiveDatagram(kind, socket, unused, consume);
    return 0;
}

// From src/Network/0x00A330C0_CNetLayer_SetResolvedHost.cpp
// FUNCTION: 0x00A330C0
void CNetLayer::SetResolvedHost(void* hostent)
{
    internal->SetResolvedHost(hostent);
}

// From src/Network/0x00A33370_CNetLayer_QueueFrame.cpp
// FUNCTION: 0x00A33370
int CNetLayer::QueueFrame(int connection, int channel, void* frame, unsigned int length, int flags)
{
    if (length == 0)
        return 0;
    unsigned short id = bufferPool->AllocateId(1);
    if (id == DAT_00B58EA8)
        return 0;
    if (bufferPool->SetData(id, frame, length, 0, 1, 0) == 0)
        return 0;
    bufferPool->ChangeRefCount(id, 1, 1);
    if (channel == 1) {
        windows[connection].QueueFramePrimary(id);
        return 1;
    }
    windows[connection].QueueFrameSecondary(id);
    return 1;
}

// From src/Network/0x00A336D0_CNetLayer_PurgeStaleEndpoints.cpp
// FUNCTION: 0x00A336D0
int CNetLayer::PurgeStaleEndpoints()
{
    internal->ClearEndpointPins();
    int* w = (int*)((char*)this + 0x20);
    int n = 4;
    do {
        if (w[-2] == 1) {
            internal->SetEndpointPin(w[0], 1);
            internal->SetEndpointPin(w[1], 1);
        }
        w += 0x254;
        n = n - 1;
    } while (n != 0);
    internal->PurgeIdleEndpoints(0x1e);
    return n + 1;
}

// From src/Network/0x00A337B0_CNetLayer_GetPlayerEndpointId.cpp
// FUNCTION: 0x00A337B0
int CNetLayer::GetPlayerEndpointId(int playerIndex, int* outEndpointId)
{
    if (players[playerIndex].inUse != 0) {
        unsigned int w = players[playerIndex].unk24;
        if (*(int*)((char*)this + w * 0x950 + 0x18) != 0) {
            *outEndpointId = *(int*)((char*)this + w * 0x950 + 0x20);
            return 1;
        }
    }
    return 0;
}

// From src/Network/0x00A338B0_CNetLayer_OpenUdpSockets.cpp
// FUNCTION: 0x00A338B0
int CNetLayer::OpenUdpSockets(int kind, int arg2, int arg3, int port)
{
    return internal->OpenUdpSockets(kind, arg2, arg3, port);
}

// From src/Network/0x00A338E0_CNetLayer_GetLocalAddressString.cpp
// FUNCTION: 0x00A338E0
void* CNetLayer::GetLocalAddressString(int kind, unsigned int index)
{
    return internal->GetLocalAddressString(kind, index);
}

// From src/Network/0x00A338F0_CNetLayer_vfunction35.cpp
// FUNCTION: 0x00A338F0
int CNetLayer::vfunction35(unsigned int index)
{
    if (index < 4) {
        return *(int *)((char *)this + 0x28 + index * 0x950);
    }
    return 0;
}

// From src/Network/0x00A33910_CNetLayer_StartSession.cpp
// FUNCTION: 0x00A33910
int CNetLayer::StartSession(void* name, unsigned int maxPlayers)
{
    if (sessionOpen == 1)
        return 0;
    sessionOpen = 1;
    reinterpret_cast<SessionNameAssignment&>(sessionName).FUN_004C2AB0(
        *static_cast<const std::wstring*>(name));
    playerPassword.Assign(L"");
    gameMasterPassword.Assign(L"");
    this->maxPlayers = maxPlayers;
    if (maxPlayers > 4)
        this->maxPlayers = 4;
    return 1;
}

// From src/Network/0x00A33980_CNetLayer_HasPlayerPassword.cpp
// FUNCTION: 0x00A33980
int CNetLayer::HasPlayerPassword()
{
    bool r;
    {
        StringTemporary s("");
        r = playerPassword.operator!=(s.value());
    }
    return r != false;
}

// From src/Network/0x00A33A00_CNetLayer_SetPlayerPassword.cpp
// FUNCTION: 0x00A33A00
int CNetLayer::SetPlayerPassword(const ECBase::ECString& password)
{
    if (sessionOpen == 0)
        return 0;
    playerPassword = password;
    return 1;
}

// From src/Network/0x00A33A30_CNetLayer_SetGameMasterPassword.cpp
// FUNCTION: 0x00A33A30
int CNetLayer::SetGameMasterPassword(const ECBase::ECString& password)
{
    if (sessionOpen == 0)
        return 0;
    gameMasterPassword = password;
    return 1;
}

// From src/Network/0x00A33A60_CNetLayer_EndSession.cpp
// FUNCTION: 0x00A33A60
int CNetLayer::EndSession()
{
    if (sessionOpen == 0)
        return 0;
    sessionOpen = 0;
    return 1;
}

// From src/Network/0x00A33A80_CNetLayer_vfunction50.cpp
// FUNCTION: 0x00A33A80
int CNetLayer::vfunction50(unsigned int code)
{
    if (code == 0x20)
        return windowState2;
    if (code == 0x10)
        return windowState1;
    return 0;
}

// From src/Network/0x00A33AB0_CNetLayer_KeepHostEndpointAlive.cpp
// FUNCTION: 0x00A33AB0
int CNetLayer::KeepHostEndpointAlive()
{
    char buf[16];
    unsigned int* local = (unsigned int*)buf;
    if (FUN_0041E870() - lastKeepAliveTick >= 3000) {
        if (joinInProgress == 0) {
            if (sessionListingMode == 1) {
                CNetLayerInternal* pi = internal;
                local[0] = pi->field_cbc;
                FindOrAddEndpoint(DAT_00B58E00, &local[0], 0, pi->field_cc8);
            } else {
                internal->IsSocketOpen(DAT_00B58E00);
            }
        }
        lastKeepAliveTick = FUN_0041E870();
    }
    return 1;
}

// From src/Network/0x00A33B50_CNetLayer_UpdateSessionEntryPing.cpp
// FUNCTION: 0x00A33B50
int CNetLayer::UpdateSessionEntryPing(unsigned int index)
{
    if (sessionListingActive == 0)
        return 0;
    if (sessionEntries[index].pingStarted == 0) {
        unsigned int k = 0;
        sessionEntries[index].pingStarted = 1;
        for (k = 0; k < 4; k++) {
            if (k < 4) sessionEntries[index].pingSendTicks[k] = 0xffffffff;
            if (k < 4) sessionEntries[index].pingReplyTicks[k] = 0xffffffff;
        }
        sessionEntries[index].pingDeadlineTick = 0xffffffff;
        return 1;
    }
    DWORD now = GetTickCount();
    for (unsigned int k = 0; k < 4; k++) {
        if (now > sessionEntries[index].pingDeadlineTick) {
            if (k < 4)
                sessionEntries[index].pingReplyTicks[k] = 0xffffffff;
            RecordSessionEntryPing(index);
            UpdateSessionEntryPing(index);
        }
    }
    return 1;
}

// From src/Network/0x00A33D90_CNetLayer_ClearSessionPageMarks.cpp
// FUNCTION: 0x00A33D90
void CNetLayer::ClearSessionPageMarks(unsigned int page)
{
    unsigned int i = sessionPageSize * page;
    if (i <= pageMarkLimit[page]) {
        do {
            if (sessionEntries[i].endpointId != DAT_00b58df4)
                sessionEntries[i].mark = 0;
            ++i;
        } while (i <= pageMarkLimit[page]);
    }
    sessionPageFlags[page] = 0;
}

// From src/Network/0x00A33DF0_CNetLayer_GetEndpointAddress.cpp
// FUNCTION: 0x00A33DF0
int CNetLayer::GetEndpointAddress(int endpointId, int* outKind, unsigned int** outAddress, int unused, unsigned int* outPort)
{
    return internal->GetEndpointAddress(endpointId, outKind, (void**)outAddress, (void*)unused, outPort);
}

// From src/Network/0x00A33E00_CNetLayer_FindOrAddEndpoint.cpp
// FUNCTION: 0x00A33E00
int CNetLayer::FindOrAddEndpoint(int kind, void* address, int flags, unsigned int port)
{
    int result = internal->FindOrAddEndpoint(kind, address, flags, port);
    if (result == DAT_00B58DF4) {
        PurgeStaleEndpoints();
        result = internal->FindOrAddEndpoint(kind, address, flags, port);
    }
    return result;
}

// From src/Network/0x00A33E50_CNetLayer_ParseAddressString.cpp
// FUNCTION: 0x00A33E50
int CNetLayer::ParseAddressString(char* text, int* outKind, unsigned int* outAddress, void* arg4, unsigned int* outPort)
{
    return internal->ParseAddressString(text, outKind, outAddress, arg4, outPort);
}

// From src/Network/0x00A33E80_CNetLayer_GetMaxPlayers.cpp
// FUNCTION: 0x00A33E80
unsigned int CNetLayer::GetMaxPlayers()
{
    return (unsigned int)(maxPlayers);
}

// From src/Network/0x00A33E90_CNetLayer_SetMaxPlayers.cpp
// FUNCTION: 0x00A33E90
void CNetLayer::SetMaxPlayers(unsigned int maxPlayers)
{
    if (maxPlayers >= 4)
        maxPlayers = 4;
    this->maxPlayers = maxPlayers;
}

// From src/Network/0x00A33EB0_CNetLayer_GetSessionName.cpp
// FUNCTION: 0x00A33EB0
void* CNetLayer::GetSessionName()
{
    return (void*)(&sessionName);
}

// From src/Network/0x00A33EC0_CNetLayer_SetSessionName.cpp
// FUNCTION: 0x00A33EC0
ECBase::ECString& CNetLayer::SetSessionName(const ECBase::ECString& name)
{
    return sessionName = name;
}

// From src/Network/0x00A33ED0_CNetLayer_GetLocalPort.cpp
// FUNCTION: 0x00A33ED0
int CNetLayer::GetLocalPort()
{
    return internal->GetBoundPort(DAT_00B58E00);
}

// From src/Network/0x00A33F00_CNetLayer_GetSessionListEntry.cpp
// FUNCTION: 0x00A33F00
void* CNetLayer::GetSessionListEntry(unsigned int index)
{
    if (index >= sessionEntryCount ||
        sessionEntries[index].endpointId == DAT_00B58DF4)
        return 0;
    return sessionEntries + index;
}

// From src/Network/0x00A34080_CNetLayer_CancelJoin.cpp
// FUNCTION: 0x00A34080
int CNetLayer::CancelJoin()
{
    if (joinInProgress == 0)
        return 0;
    hostConnected = 0;
    joinInProgress = 0;
    joinResultReady = 0;
    joinResult = 0;
    field431e8 = DAT_00B58DF4;
    joinEndpointId = DAT_00B58DF4;
    joinDeadlineTick = 0;
    return 1;
}

// From src/Network/0x00A340D0_CNetLayer_GetJoinStatus.cpp
// FUNCTION: 0x00A340D0
int CNetLayer::GetJoinStatus()
{
    if (IsConnectedToHost() == 0 && joinInProgress == 0)
        return joinStatus;
    return 0;
}

// From src/Network/0x00A34100_CNetLayer_PollJoin.cpp
// FUNCTION: 0x00A34100
int CNetLayer::PollJoin()
{
    if (joinInProgress != 0) {
        if (joinResultReady == 1) {
            return joinResult;
        }
        DWORD now = FUN_0041E870();
        if (joinDeadlineTick <= now) {
            joinResultReady = 0;
            joinResult = 0;
            joinStatus = 7;
        } else {
            return 2;
        }
    }
    return 0;
}

// From src/Network/0x00A34160_CNetLayer_DisconnectIfConnected.cpp
// FUNCTION: 0x00A34160
int CNetLayer::DisconnectIfConnected()
{
    if (IsConnectedToHost() == 0)
        return 0;
    DisconnectFromHost();
    return 1;
}

// From src/Network/0x00A34250_CNetLayer_RemovePlayer.cpp
// FUNCTION: 0x00A34250
int CNetLayer::RemovePlayer(int playerId, int a2, int a3, int a4)
{
    if (sessionOpen == 0)
        return 0;
    int id = playerId;
    players[id].Clear();
    if (FindActiveConnection(id, &playerId) == 1)
    {
        windows[playerId].ReleaseAllFrames();
    }
    return 1;
}

// From src/Network/0x00A342B0_CNetLayer_BeginResolveHost.cpp
// FUNCTION: 0x00A342B0
int CNetLayer::BeginResolveHost(void* host, int seconds)
{
    if (resolvingHost == 1)
        return 0;
    resolvingHost = 1;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = FUN_0041E870() + seconds * 1000;
    unsigned int pos = ((ECBase::ECString*)host)->find(L':', 0);
    if (pos != 0xffffffff) {
        internal->BeginResolveHost(((ECBase::ECString*)host)->Left(pos));
    } else {
        internal->BeginResolveHost(*(ECBase::ECString*)host);
    }
    return 1;
}

// From src/Network/0x00A343A0_CNetLayer_PollResolveHost.cpp
// FUNCTION: 0x00A343A0
int CNetLayer::PollResolveHost(void* outAddress)
{
    if (resolvingHost == 0)
        return 0;
    unsigned int now = FUN_0041E870();
    if (resolveDeadlineTick <= now) {
        resolveFinished = 1;
        resolveResult = 0;
    }
    if (resolveFinished != 1) {
        if (internal->PollResolveHost() == DAT_00B58E2C)
            return 2;
        resolveFinished = 1;
        int r = internal->PollResolveHost();
        resolveResult = r;
        if (r == 1)
            internal->GetResolvedAddress((unsigned int*)outAddress);
    }
    return resolveResult;
}

// From src/Network/0x00A34430_CNetLayer_EndResolveHost.cpp
// FUNCTION: 0x00A34430
int CNetLayer::EndResolveHost()
{
    internal->EndResolveHost();
    if (resolvingHost == 0)
        return 0;
    resolvingHost = 0;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = 0;
    return 1;
}

// From src/Network/0x00A34470_CNetLayer_Update.cpp
// FUNCTION: 0x00A34470
int CNetLayer::Update(unsigned int mask)
{
    int one = 1;
    if (mask == 0x400000) {
        if (sessionListingActive == one) {
            KeepHostEndpointAlive();
            if (FUN_0041E870() - lastListingPollTick >= 10000) {
                lastListingPollTick = FUN_0041E870();
                if (historyHostCount > 0 && historyHosts != 0)
                    RegisterListedHostEndpoints(1);
                if (favoriteHostCount > 0 && favoriteHosts != 0)
                    RegisterListedHostEndpoints(2);
                if (buddyHostCount > 0 && buddyHosts != 0)
                    RegisterListedHostEndpoints(3);
            }
        }
        if (joinInProgress == one) {
            if (PollJoin() == 0)
                CancelJoin();
        }
    } else if (mask == 0x800000) {
        if (FUN_0041E870() - lastEndpointPurgeTick >= 30000) {
            lastEndpointPurgeTick = FUN_0041E870();
            PurgeStaleEndpoints();
        }
    }
    anyWindowHasQueuedOutgoing = 0;
    unsigned int i = 0;
    CNetLayerWindow* w = windows;
    do {
        if (w->unk8 == one) {
            if (w->HasQueuedOutgoing() == one)
                anyWindowHasQueuedOutgoing = one;
            w->Service(mask);
        }
        i = i + one;
        w = (CNetLayerWindow*)((char*)w + 0x950);
    } while (i <= highestWindowIndex);
    return 1;
}

// From src/Network/0x00A345D0_CNetLayer_GetLocalHostAddressString.cpp
// FUNCTION: 0x00A345D0
void* CNetLayer::GetLocalHostAddressString()
{
    return internal->GetLocalHostAddressString();
}

// From src/Network/0x00A34610_CNetLayer_BuildCrc32Table.cpp
// FUNCTION: 0x00A34610
void CNetLayer::BuildCrc32Table()
{
    for (unsigned int i = 0; i <= 0xff; ++i) {
        unsigned int c = i;
        for (int k = 8; k != 0; --k) {
            if (c & 1)
                c = (c >> 1) ^ 0xedb88320;
            else
                c = c >> 1;
        }
        crc32Table[i] = c;
    }
}

// From src/Network/0x00A34650_CNetLayer_ComputeCrc32.cpp
// FUNCTION: 0x00A34650
unsigned int CNetLayer::ComputeCrc32(void* data, unsigned int length)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    if (!(length <= 0)) {
        const unsigned char* p = (const unsigned char*)data;
        do {
            unsigned int t = crc32Table[(p[i] ^ crc) & 0xff];
            ++i;
            crc = (crc >> 8) ^ t;
        } while (i < length);
    }
    return crc;
}

// From src/Network/0x00A346A0_CNetLayer_StampFrameChecksum.cpp
// FUNCTION: 0x00A346A0
void CNetLayer::StampFrameChecksum(void* packet, unsigned int length)
{
    if (length >= DAT_00B58E10) {
        unsigned int skip = DAT_00B58E14;
        unsigned int crc = ComputeCrc32((char*)packet + skip, length - skip);
        unsigned short v = (unsigned short)crc;
        ((unsigned char*)packet)[1] = (unsigned char)(v >> 8);
        ((unsigned char*)packet)[2] = (unsigned char)v;
    }
}

// From src/Network/0x00A346D0_CNetLayer_VerifyFrameChecksum.cpp
// FUNCTION: 0x00A346D0
int CNetLayer::VerifyFrameChecksum(void* packet, unsigned int length)
{
    if (length < DAT_00B58E10)
        return 0;
    unsigned int crc = ComputeCrc32((char*)packet + DAT_00B58E14, length - DAT_00B58E14);
    unsigned short stored = (unsigned short)(((unsigned char*)packet)[1] * 0x100 + ((unsigned char*)packet)[2]);
    if (stored == (unsigned short)crc && *(char*)packet == 'R')
        return 1;
    return 0;
}

// From src/Network/0x00A34730_CNetLayer_SendToEndpoint.cpp
// FUNCTION: 0x00A34730
int CNetLayer::SendToEndpoint(int endpointId, void* data, unsigned int length, int kind, int port)
{
    if (endpointId != -1)
        return internal->SendDatagram(endpointId, data, length, kind, (unsigned short)port);
    return 0;
}

// From src/Network/0x00A34760_CNetLayer_ReceiveTcpSocket.cpp
// FUNCTION: 0x00A34760
int CNetLayer::ReceiveTcpSocket(void* socketIndex, void* buffer, void* length)
{
    return internal->ReceiveTcpSocket(static_cast<int*>(socketIndex), static_cast<char**>(buffer), static_cast<int*>(length));
}

// From src/Network/0x00A34770_CNetLayer_SendTcpSocket.cpp
// FUNCTION: 0x00A34770
int CNetLayer::SendTcpSocket(int socketIndex, void* data, int length)
{
    return internal->SendTcpSocket(socketIndex, data, length);
}

// From src/Network/0x00A347D0_CNetLayer_DeliverUnconnectedDatagram.cpp
// FUNCTION: 0x00A347D0
int CNetLayer::DeliverUnconnectedDatagram(unsigned int endpointId, void* data, unsigned int size)
{
    return reinterpret_cast<Stub*>(owner)->ReturnOne_16(endpointId, data, size, 1);
}

// From src/Network/0x00A34BE0_CNetLayer_SendDatagram.cpp
// FUNCTION: 0x00A34BE0
int CNetLayer::SendDatagram(int endpointId, void* data, unsigned int length, int kind, int port)
{
    if (length <= DAT_00B58E08) {
        length = length;
        return SendToEndpoint(endpointId, data, length, kind, port);
    }
    return 0;
}

// From src/Network/0x00A34C00_CNetLayer_GetPlayerPassword.cpp
// FUNCTION: 0x00A34C00
void* CNetLayer::GetPlayerPassword()
{
    ECBase::ECString* result = &g_emptyString;
    if (sessionOpen != 0)
        result = &playerPassword;
    return result;
}

// From src/Network/0x00A34C20_CNetLayer_GetGameMasterPassword.cpp
// FUNCTION: 0x00A34C20
void* CNetLayer::GetGameMasterPassword()
{
    void* result = &g_emptyString;
    if (sessionOpen != 0)
        result = &gameMasterPassword;
    return result;
}

// From src/Network/0x00A34FC0_CNetLayer_GetHostAddressPortString.cpp
// FUNCTION: 0x00A34FC0
void* CNetLayer::GetHostAddressPortString()
{
    if (hostWindowIndex == -1) return &g_emptyString;
    HostWindow* w = (HostWindow*)((char*)this + hostWindowIndex * 0x950);
    int active = w->active;
    if (active == 0) return &g_emptyString;
    unsigned int endpointId = w->endpointId;
    if (endpointId == DAT_00B58DF4) return &g_emptyString;
    static ECBase::ECString s_text;
    s_text = *(ECBase::ECString*)internal->GetEndpointAddressString(endpointId);
    int port = internal->GetEndpointPort(endpointId);
    void* arg = DAT_00C4BE6C;
    if (DAT_00C4BE80 < 8) arg = &DAT_00C4BE6C;
    ECBase::ECString::Format(&s_text, L"%ls:%u", arg, port);
    return &g_emptyString;
}

// From src/Network/0x00A35640_CNetLayer_GetPlayerInfo.cpp
// FUNCTION: 0x00A35640
void* CNetLayer::GetPlayerInfo(unsigned int index)
{
    if (index <= 4)
        return this->players + index;
    return 0;
}

// From src/Network/0x00A35660_CNetLayer_HasSessionListEntries.cpp
// FUNCTION: 0x00A35660
int CNetLayer::HasSessionListEntries()
{
    if (sessionEntries != 0 && sessionEntries->endpointId != DAT_00B58DF4)
        return 1;
    return 0;
}

// From src/Network/0x00A35680_CNetLayer_IsConnectedToHost.cpp
// FUNCTION: 0x00A35680
int CNetLayer::IsConnectedToHost()
{
    if (hostWindowIndex != -1 && hostConnected != 0)
        return 1;
    return 0;
}

// From src/Network/0x00A356A0_CNetLayer_GetStartMenuReturnArgument.cpp
// FUNCTION: 0x00A356A0
unsigned int CNetLayer::GetStartMenuReturnArgument()
{
    return (unsigned int)(startMenuReturnArgument);
}

// From src/Network/0x00A356B0_CNetLayer_SetStartMenuReturnArgument.cpp
// FUNCTION: 0x00A356B0
void CNetLayer::SetStartMenuReturnArgument(unsigned int value)
{
    startMenuReturnArgument = value;
}

// From src/Network/0x00A356C0_CNetLayer_SetSessionEntryMark.cpp
// FUNCTION: 0x00A356C0
void CNetLayer::SetSessionEntryMark(unsigned int index, int value)
{
    if (value == 1)
        sessionPageFlags[index / sessionPageSize] = 1;
    sessionEntries[index].mark = value;
}

// From src/Network/0x00A35700_CNetLayer_GetSessionPageFlag.cpp
// FUNCTION: 0x00A35700
unsigned int CNetLayer::GetSessionPageFlag(unsigned int page)
{
    return sessionPageFlags[page];
}

// From src/Network/0x00A35710_CNetLayer_vfunction60.cpp
// FUNCTION: 0x00A35710
unsigned int CNetLayer::vfunction60()
{
    return (unsigned int)(windowState2);
}

// From src/Network/0x00A35720_CNetLayer_vfunction67.cpp
// FUNCTION: 0x00A35720
void CNetLayer::vfunction67(unsigned short value)
{
    field43240 = value;
}

// From src/Network/0x00A35730_CNetLayer_vfunction68.cpp
// FUNCTION: 0x00A35730
unsigned short CNetLayer::vfunction68()
{
    return field43240;
}

// From src/Network/0x00A35740_CNetLayer_vfunction70.cpp
// FUNCTION: 0x00A35740
unsigned int CNetLayer::vfunction70()
{
    return (unsigned int)(anyWindowHasQueuedOutgoing);
}

// From src/Network/0x00A35750_CNetLayer_GetJoinedSessionInfo.cpp
// FUNCTION: 0x00A35750
void* CNetLayer::GetJoinedSessionInfo()
{
    return (void*)(joinedSession);
}

// From src/Network/0x00A35760_CNetLayer_CNetLayer.cpp
// FUNCTION: 0x00A35760
CNetLayer::~CNetLayer()
{
    if (initialized == 1)
        Shutdown();
    CNetLayerSessionInfo* info = joinedSession;
    if (info != 0) {
        info->CNetLayerSessionInfo::~CNetLayerSessionInfo();
        operator delete(info);
        joinedSession = 0;
    }
}

// From src/Network/0x00A35860_CNetLayer_CreateInstance.cpp
// FUNCTION: 0x00A35860
void* CNetLayer::CreateInstance()
{
    return new CNetLayer();
}
