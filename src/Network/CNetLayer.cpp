// The original translation unit of the object 0x00A32B20..0x00A358F0, functions in exe order.

#include "PCH/CorePCH.h"
#include "CNetLayer.h"
#include <winsock2.h>
#include <windows.h>
#ifdef SendMessage
#undef SendMessage
#endif
#include <string.h>
#include "CClientExoApp.h"
#include "CNetLayerBufferPool.h"
#include "CNetLayerInternal.h"
#include "CNetLayerPlayerInfo.h"
#include "CNetLayerSessionInfo.h"
#include "CNetLayerSessionListEntry.h"
#include "CNetLayerWindow.h"
#include "ECBase/ECString.h"
#include "Gff4/FlatFile.h"
#include "INetLayer.h"
#include "ZStream.h"
#include "VC8StringOperations.h"
struct hostent;

extern const unsigned int DAT_00B58DF4;

extern const int DAT_00B58E00;

extern const unsigned int DAT_00B58E08;

extern const unsigned int DAT_00B58E10;

extern const unsigned int DAT_00B58E14;

extern const unsigned int DAT_00B58E1C;

extern const int DAT_00B58E2C;

extern const unsigned short DAT_00B58EA8;

extern ECBase::ECString g_emptyString;

extern "C" unsigned long __stdcall GetTickCount(); // called through the import thunk, not dllimport

extern "C"
{
    int __cdecl uncompress(unsigned char *dest, unsigned long *decodedLength, const unsigned char *source,
                           unsigned long sourceLen);

    int __cdecl inflate(ZStream *strm, int flush);

    int __cdecl deflate(ZStream *strm, int flush);

    int __cdecl compress2(unsigned char *dest, unsigned long *destLen, const unsigned char *source,
                          unsigned long sourceLen, int level);
}
// FUNCTION: 0x00A32B20
inline INetLayer::~INetLayer()
{
}

static inline unsigned int GetSessionEntryPingReply(CNetLayerSessionListEntry *entries, unsigned int i, unsigned int k)
{
    return k < 4 ? entries[i].pingReplyTicks[k] : 0xffffffff;
}

static inline unsigned int GetSessionEntryPingSend(CNetLayerSessionListEntry *entries, unsigned int i, unsigned int k)
{
    return k < 4 ? entries[i].pingSendTicks[k] : 0xffffffff;
}

// CNetLayer message flags, target IDs, update masks, state codes, and timeout/buffer constants
// (GOG .rdata 0x00B5889C..0x00B5890B, 112 B).
extern const int DAT_00B5889C = 1;

extern const int DAT_00B588A0 = 2;

extern const int DAT_00B588A4 = 4;

extern const int DAT_00B588A8 = 16;

extern const int DAT_00B588AC = 32;

extern const int DAT_00B588B0 = -1;

extern const int DAT_00B588B4 = -2;

extern const int DAT_00B588B8 = -3;

extern const int DAT_00B588BC = -9;

extern const int DAT_00B588C0 = 4194304;

extern const int DAT_00B588C4 = 8388608;

extern const unsigned char DAT_00B588C8 = 1;

extern const unsigned char DAT_00B588C9 = 2;

extern const unsigned char DAT_00B588CA = 3;

extern const unsigned char DAT_00B588CB = 4;

extern const unsigned char DAT_00B588CC = 5;

extern const unsigned char DAT_00B588CD = 6;

extern const unsigned char DAT_00B588CE = 7;

extern const unsigned char DAT_00B588CF = 8;

extern const unsigned char DAT_00B588D0 = 9;

extern const unsigned char DAT_00B588D1 = 10;

extern const unsigned char DAT_00B588D2 = 11;

extern const unsigned char DAT_00B588D3 = 12;

extern const unsigned char DAT_00B588D4 = 13;

extern const unsigned char DAT_00B588D5 = 15;

extern const unsigned char DAT_00B588D6 = 16;

extern const unsigned char DAT_00B588D7 = 32;

extern const int DAT_00B588D8 = 384;

extern const int DAT_00B588DC = 2;

extern const int DAT_00B588E0 = 7285;

extern const int DAT_00B588E4 = 2;

extern const int DAT_00B588E8 = 131072;

extern const int DAT_00B588EC = 128;

extern const int DAT_00B588F0 = 7;

extern const int DAT_00B588F4 = 3000;

extern const int DAT_00B588F8 = 10000;

extern const int DAT_00B588FC = 30000;

extern const int DAT_00B58900 = 2;

extern const int DAT_00B58904 = -1;

extern const int DAT_00B58908 = 30;

extern const unsigned int DAT_00B58E0C;

// FUNCTION: 0x00A32B50
CNetLayerSessionInfo::CNetLayerSessionInfo()
{
    minPlayers = 255;
    maxPlayers = 255;
    sessionId = 0;
    playerCount = 0;
    sessionFlags = 0;
    protocolVersion = 1;
    gameType = 0;
    pvpSetting = 0;
    isActive = 1;
    difficulty = 0;
}

// FUNCTION: 0x00A32BE0
CNetLayerSessionListEntry::CNetLayerSessionListEntry()
{
    endpointId = DAT_00B58DF4;
    portEndpointId = DAT_00B58DF4;
    unk24 = 0;
    memset(pingSendTicks, 0, sizeof(pingSendTicks));
    memset(pingReplyTicks, 0, sizeof(pingReplyTicks));
    pingTotal = 0;
    pingCount = 0;
    pingStarted = 0;
    pingDeadlineTick = 0xffffffff;
    sessionInfo = new CNetLayerSessionInfo();
    mark = 0;
    unk68 = 0;
    unk6C = 0;
}

// FUNCTION: 0x00A32CB0
CNetLayerSessionInfo::~CNetLayerSessionInfo()
{
}

// FUNCTION: 0x00A32D20
CNetLayerSessionInfo *CNetLayerSessionInfo::AssignFromListEntry(const CNetLayerSessionListEntry *entry)
{
    sessionId = entry->sessionInfo->sessionId;
    minPlayers = entry->sessionInfo->minPlayers;
    maxPlayers = entry->sessionInfo->maxPlayers;
    playerCount = entry->sessionInfo->playerCount;
    sessionFlags = entry->sessionInfo->sessionFlags;
    first = entry->sessionInfo->first;
    protocolVersion = entry->sessionInfo->protocolVersion;
    gameType = entry->sessionInfo->gameType;
    pvpSetting = entry->sessionInfo->pvpSetting;
    isActive = entry->sessionInfo->isActive;
    second = entry->sessionInfo->second;
    third = entry->sessionInfo->third;
    difficulty = entry->sessionInfo->difficulty;
    buildVersion = entry->sessionInfo->buildVersion;
    regionId = entry->sessionInfo->regionId;
    isPrivate = entry->sessionInfo->isPrivate;
    return this;
}

// FUNCTION: 0x00A32DE0
CNetLayerPlayerInfo::~CNetLayerPlayerInfo()
{
}

// FUNCTION: 0x00A32E90
int CNetLayer::Initialize(CClientExoApp *owner)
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
    CNetLayerPlayerInfo *p = players;
    CNetLayerWindow *w = windows;
    int count = 4;
    do
    {
        w->Reset(this);
        p->Clear();
        ++w;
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

// FUNCTION: 0x00A330A0
int CNetLayer::ReceiveDatagram(int kind, unsigned int socket, int unused, int consume)
{
    if (initialized == 1)
        return internal->ReceiveDatagram(kind, socket, unused, consume);
    return 0;
}

// FUNCTION: 0x00A330C0
void CNetLayer::SetResolvedHost(hostent *hostent)
{
    internal->SetResolvedHost(hostent);
}

// FUNCTION: 0x00A330D0
int CNetLayer::DecodeAndDeliverFrame(int sender, void *frame, unsigned int length)
{
    unsigned char *out;
    unsigned int size;
    unsigned long decodedLength;
    int usingStream;
    ZStream *stream;
    int result;

    if (length < DAT_00B58E10)
        return 0;
    const CNetLayerWindow::FrameHeader *header = CNetLayerWindow::GetFrameHeader(frame);
    unsigned char *bytes = static_cast<unsigned char *>(frame);
    if ((header->messageFlags & 4) == 0)
        return owner->DeliverFrame(sender, bytes + DAT_00B58E10, length - DAT_00B58E10, 0);
    if (length < DAT_00B58E10 + 4)
        return 0;
    {
        const unsigned char *payload = bytes + DAT_00B58E10;
        decodedLength = payload[0];
        decodedLength += payload[1] << 8;
        decodedLength += payload[2] << 16;
        decodedLength += payload[3] << 24;
        size = decodedLength;
    }
    if (size > 0x100000)
        return 0;
    if (size >= sizeof(bufferB))
        out = new unsigned char[size];
    else
        out = (unsigned char *)bufferB;
    if (out == 0)
        return 0;

    usingStream = false;
    stream = 0;
    if ((header->messageFlags & 1) == 0)
    {
        result = uncompress(out, &decodedLength, bytes + DAT_00B58E10 + 4, length - DAT_00B58E10 - 4);
    }
    else
    {
        if (sender == -2)
            goto deliver;
        unsigned int i = 0;
        unsigned int limit = highestWindowIndex;
        do
        {
            CNetLayerWindow &window = windows[i];
            if (window.inUse == 1 && window.connectionId == sender && window.inflStream != 0)
            {
                stream = windows[i].inflStream;
                stream->nextIn = bytes + DAT_00B58E10 + 4;
                stream->avail_in = length - DAT_00B58E10 - 4;
                usingStream = true;
                stream->total_in = 0;
                stream->next_out = (int)out;
                stream->avail_out = size;
                stream->total_out = 0;
                result = inflate(stream, 2);
                size -= stream->avail_out;
                goto decoded;
            }
            ++i;
        } while (i <= limit);
        goto deliver;
    }
decoded:
    if (result != 0)
    {
        if (size >= sizeof(bufferB))
            delete[] out;
        size *= 2;
        decodedLength = size;
        if (size >= sizeof(bufferB))
            out = new unsigned char[size];
        else
            out = (unsigned char *)bufferB;
        if (out != 0)
        {
            if (!usingStream)
            {
                result = uncompress(out, &decodedLength, bytes + DAT_00B58E10 + 4, length - DAT_00B58E10 - 4);
            }
            else
            {
                stream->nextIn = bytes + DAT_00B58E10 + 4;
                stream->avail_in = length - DAT_00B58E10 - 4;
                stream->total_in = 0;
                stream->next_out = (int)out;
                stream->avail_out = size;
                stream->total_out = 0;
                result = inflate(stream, 2);
                size -= stream->avail_out;
            }
            if (result == 0)
                goto deliver;
            if (size >= sizeof(bufferB))
                delete[] out;
        }
        return 0;
    }
deliver:
    result = owner->DeliverFrame(sender, out, decodedLength, 0);
    if (size >= sizeof(bufferB))
        delete[] out;
    return result;
}

// FUNCTION: 0x00A33370
int CNetLayer::QueueFrame(int connection, int channel, const void *frame, unsigned int length, int flags)
{
    if (length == 0)
        return 0;
    unsigned short id = bufferPool->AllocateId(1);
    if (id == DAT_00B58EA8)
        return 0;
    if (bufferPool->SetData(id, frame, length, 0, 1, 0) == 0)
        return 0;
    bufferPool->ChangeRefCount(id, 1, 1);
    if (channel == 1)
    {
        windows[connection].QueueFramePrimary(id);
        return 1;
    }
    windows[connection].QueueFrameSecondary(id);
    return 1;
}

// FUNCTION: 0x00A33420
int CNetLayer::QueueOutgoingMessage(int target, const void *data, unsigned int size, unsigned int flags)
{
    unsigned int i = 0;
    do
    {
        if (windows[i].connectionId == target ||
            (windows[i].connectionId != -2 &&
             ((windows[i].inUse == 1 && target == -1) ||
              (target == -9 && GetPlayerInfo(windows[i].connectionId)->isGameMaster == 1))))
        {
            int channel;
            unsigned char *frame;
            unsigned int len;
            if ((flags & 4) != 0)
            {
                channel = 0;
                frame = windows[i].frame0;
                len = windows[i].frame0Length;
            }
            else
            {
                channel = 1;
                frame = windows[i].frame1;
                len = windows[i].frame1Length;
            }

            int flushed = 0;
            unsigned int flag2 = flags & 2;
            if (flag2 != 0 && len > 0)
            {
                QueueFrame(i, channel, frame, len, 1);
                len = 0;
                flushed = 1;
                memset(frame, 0, 0x3c0);
            }

            unsigned int remaining = size;
            unsigned int chunkCount = 0;
            while (remaining > 0 || chunkCount == 0)
            {
                if (DAT_00B58E10 + remaining + len > DAT_00B58E08)
                {
                    QueueFrame(i, channel, frame, len, 1);
                    len = 0;
                    flushed = 1;
                    memset(frame, 0, 0x3c0);
                }

                unsigned char *hdr = frame + len;
                len += DAT_00B58E10;
                memset(hdr, 0, DAT_00B58E10);

                if (chunkCount == 0)
                {
                    if ((flags & 0x10) != 0)
                    {
                        hdr[7] |= 4;
                    }
                    if ((flags & 0x20) != 0)
                    {
                        hdr[7] |= 1;
                    }
                    hdr[7] |= 2;
                    hdr[8] = 0;
                    hdr[9] = 1;
                    hdr[11] = size;
                    if (size > 0xffff)
                    {
                        hdr[7] |= 0x80;
                        hdr[10] = size >> 8;
                        hdr[12] = size >> 24;
                        hdr[13] = size >> 16;
                    }
                    else
                    {
                        hdr[7] &= 0x7f;
                        hdr[10] = size >> 8;
                        hdr[12] = 0;
                        hdr[13] = 0;
                    }
                }

                if (channel == 1)
                {
                    hdr[7] |= 8;
                }
                chunkCount += 1;

                unsigned int chunk = DAT_00B58E08 - len;
                if (chunk > remaining)
                {
                    chunk = remaining;
                }
                if (chunk > 0)
                {
                    memcpy(frame + len, static_cast<const unsigned char *>(data) + (size - remaining), chunk);
                }
                len += chunk;
                remaining -= chunk;
            }

            if (flag2 != 0 || len >= DAT_00B58E0C)
            {
                QueueFrame(i, channel, frame, len, 1);
                len = 0;
                flushed = 1;
                memset(frame, 0, 0x3c0);
            }
            if (flushed == 1 || len == 0)
            {
                windows[i].StartSendTimer();
            }
            if (channel == 1)
            {
                windows[i].frame1Length = len;
            }
            else
            {
                windows[i].frame0Length = len;
            }
        }
        i++;
    } while (i < 4);
    return 1;
}

// FUNCTION: 0x00A336D0
int CNetLayer::PurgeStaleEndpoints()
{
    internal->ClearEndpointPins();
    for (unsigned int i = 0; i < 4; ++i)
    {
        CNetLayerWindow &window = windows[i];
        if (window.inUse == 1)
        {
            internal->SetEndpointPin(window.endpointId, 1);
            internal->SetEndpointPin(window.endpointAddress, 1);
        }
    }
    internal->PurgeIdleEndpoints(30);
    return 1;
}

// FUNCTION: 0x00A33730
int CNetLayer::FindConnectionByEndpoint(int endpointId, int *outIndex)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (windows[i].inUse == 1 && windows[i].endpointId == endpointId)
        {
            *outIndex = i;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00A33770
int CNetLayer::FindActiveConnection(int id, int *outIndex)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (windows[i].inUse == 1 && windows[i].connectionId == id)
        {
            *outIndex = i;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00A337B0
int CNetLayer::GetPlayerEndpointId(int playerIndex, int *outEndpointId)
{
    if (players[playerIndex].inUse != 0)
    {
        unsigned int windowIndex = players[playerIndex].windowIndex;
        if (windows[windowIndex].inUse != 0)
        {
            *outEndpointId = windows[windowIndex].endpointId;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00A337F0
int CNetLayer::AllocateConnection(int idA, int idB, int *outIndex)
{
    const unsigned int noWindow = 0xffffffff;
    unsigned int freeIndex = noWindow;
    for (unsigned int i = 0; i < 4; ++i)
    {
        CNetLayerWindow *w = &windows[i];
        if (w->inUse == 1 && w->endpointId == idB && w->endpointAddress == idA)
        {
            *outIndex = i;
            return 1;
        }
        if (freeIndex == noWindow && w->inUse == 0)
            freeIndex = i;
    }
    if (freeIndex != noWindow)
    {
        windows[freeIndex].endpointId = idB;
        CNetLayerWindow *w = &windows[freeIndex];
        windows[freeIndex].inUse = 1;
        windows[freeIndex].connectionId = freeIndex;
        windows[freeIndex].endpointAddress = idA;
        w->StartSendTimer();
        w->StartAckTimer();
        w->StartIdleTimer();
        w->ResetCompressionStreams();
        if (highestWindowIndex < freeIndex)
            highestWindowIndex = freeIndex;
        *outIndex = freeIndex;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00A338B0
int CNetLayer::OpenUdpSockets(int kind, int arg2, int arg3, int port)
{
    return internal->OpenUdpSockets(kind, arg2, arg3, port);
}

// FUNCTION: 0x00A338C0
int CNetLayer::CloseUdpSockets(int kind)
{
    return internal->CloseUdpSockets(kind);
}

// FUNCTION: 0x00A338D0
int CNetLayer::GetLocalAddressCount(int kind)
{
    return internal->GetLocalAddressCount(kind);
}

// FUNCTION: 0x00A338E0
ECBase::ECString *CNetLayer::GetLocalAddressString(int kind, unsigned int index)
{
    return internal->GetLocalAddressString(kind, index);
}

// FUNCTION: 0x00A338F0
int CNetLayer::vfunction35(unsigned int index)
{
    if (index < 4)
    {
        return windows[index].averagePingMs;
    }
    return 0;
}

// FUNCTION: 0x00A33910
int CNetLayer::StartSession(ECBase::ECString *name, unsigned int maxPlayers)
{
    if (sessionOpen == 1)
        return 0;
    sessionOpen = 1;
    sessionName = *name;
    playerPassword.Assign(L"");
    gameMasterPassword.Assign(L"");
    this->maxPlayers = maxPlayers;
    if (maxPlayers > 4)
        this->maxPlayers = 4;
    return 1;
}

static inline bool StringNotEqual(const ECBase::ECString &lhs, const ECBase::ECString &rhs)
{
    return lhs != &rhs;
}

// FUNCTION: 0x00A33980
int CNetLayer::HasPlayerPassword()
{
    bool r = StringNotEqual(playerPassword, "");
    return r != false;
}

// FUNCTION: 0x00A33A00
int CNetLayer::SetPlayerPassword(const ECBase::ECString &password)
{
    if (sessionOpen == 0)
        return 0;
    playerPassword = password;
    return 1;
}

// FUNCTION: 0x00A33A30
int CNetLayer::SetGameMasterPassword(const ECBase::ECString &password)
{
    if (sessionOpen == 0)
        return 0;
    gameMasterPassword = password;
    return 1;
}

// FUNCTION: 0x00A33A60
int CNetLayer::EndSession()
{
    if (sessionOpen == 0)
        return 0;
    sessionOpen = 0;
    return 1;
}

// FUNCTION: 0x00A33A80
int CNetLayer::vfunction50(unsigned int code)
{
    if (code == 0x20)
        return windowState2;
    if (code == 0x10)
        return windowState1;
    return 0;
}

// FUNCTION: 0x00A33AB0
int CNetLayer::KeepHostEndpointAlive()
{
    char address[16];
    if (GetTickCount() - lastKeepAliveTick >= 3000)
    {
        if (joinInProgress == 0)
        {
            if (sessionListingMode == 1)
            {
                CNetLayerInternal *pi = internal;
                memcpy(address, &pi->listingHostIpv4Address, sizeof(pi->listingHostIpv4Address));
                FindOrAddEndpoint(DAT_00B58E00, address, 0, pi->listingHostPort);
            }
            else
            {
                internal->IsSocketOpen(DAT_00B58E00);
            }
        }
        lastKeepAliveTick = GetTickCount();
    }
    return 1;
}

// FUNCTION: 0x00A33B50
int CNetLayer::UpdateSessionEntryPing(unsigned int index)
{
    if (sessionListingActive == 0)
        return 0;
    if (sessionEntries[index].pingStarted == 0)
    {
        sessionEntries[index].pingStarted = 1;
        for (unsigned int k = 0; k < 4; ++k)
        {
            if (k < 4)
                sessionEntries[index].pingSendTicks[k] = 0xffffffff;
            if (k < 4)
                sessionEntries[index].pingReplyTicks[k] = 0xffffffff;
        }
        sessionEntries[index].pingDeadlineTick = 0xffffffff;
        return 1;
    }
    DWORD now = GetTickCount();
    for (unsigned int k = 0; k < 4; k++)
    {
        if (now > sessionEntries[index].pingDeadlineTick)
        {
            if (k < 4)
                sessionEntries[index].pingReplyTicks[k] = 0xffffffff;
            RecordSessionEntryPing(index);
            UpdateSessionEntryPing(index);
        }
    }
    return 1;
}

// FUNCTION: 0x00A33C30
int CNetLayer::RecordSessionEntryPing(unsigned int index)
{
    int k;
    for (k = 3; k >= 0; k--)
    {
        if (GetSessionEntryPingReply(sessionEntries, index, k) == 0xffffffff)
            goto clear;
    }

    for (k = 3; k >= 0; k--)
    {
        int elapsed;
        if (GetSessionEntryPingReply(sessionEntries, index, k) < GetSessionEntryPingSend(sessionEntries, index, k))
            elapsed = 10;
        else
            elapsed =
                GetSessionEntryPingReply(sessionEntries, index, k) - GetSessionEntryPingSend(sessionEntries, index, k);
        CNetLayerSessionListEntry &entry = sessionEntries[index];
        entry.pingTotal += elapsed;
        ++entry.pingCount;
        SetSessionEntryMark(index, 1);
    }

clear:
    for (int j = 0; j < 4; ++j)
    {
        unsigned int sample = j;
        if (sample < 4)
            sessionEntries[index].pingSendTicks[sample] = 0xffffffff;
        if (sample < 4)
            sessionEntries[index].pingReplyTicks[sample] = 0xffffffff;
    }
    sessionEntries[index].pingDeadlineTick = 0xffffffff;
    sessionEntries[index].pingStarted = 0;
    return 1;
}

// FUNCTION: 0x00A33D90
void CNetLayer::ClearSessionPageMarks(unsigned int page)
{
    unsigned int i = sessionPageSize * page;
    if (i <= pageMarkLimit[page])
    {
        do
        {
            if (sessionEntries[i].endpointId != DAT_00B58DF4)
                sessionEntries[i].mark = 0;
            ++i;
        } while (i <= pageMarkLimit[page]);
    }
    sessionPageFlags[page] = 0;
}

// FUNCTION: 0x00A33DF0
int CNetLayer::GetEndpointAddress(int endpointId, int *outKind, unsigned int **outAddress, int unused,
                                  unsigned int *outPort)
{
    return internal->GetEndpointAddress(endpointId, outKind, outAddress, unused, outPort);
}

// FUNCTION: 0x00A33E00
int CNetLayer::FindOrAddEndpoint(int kind, const void *address, void *unused, unsigned int port)
{
    int result = internal->FindOrAddEndpoint(kind, address, unused, port);
    if (result == DAT_00B58DF4)
    {
        PurgeStaleEndpoints();
        result = internal->FindOrAddEndpoint(kind, address, unused, port);
    }
    return result;
}

// FUNCTION: 0x00A33E50
int CNetLayer::ParseAddressString(const char *text, int *outKind, unsigned int *outAddress, void *arg4,
                                  unsigned int *outPort)
{
    return internal->ParseAddressString(text, outKind, outAddress, arg4, outPort);
}

// FUNCTION: 0x00A33E60
void CNetLayer::QueueReceivedDatagram(const void *data, unsigned int size)
{
    internal->QueueReceivedDatagram(data, size, 0);
}

// FUNCTION: 0x00A33E80
unsigned int CNetLayer::GetMaxPlayers()
{
    return (maxPlayers);
}

// FUNCTION: 0x00A33E90
void CNetLayer::SetMaxPlayers(unsigned int maxPlayers)
{
    if (maxPlayers >= 4)
        maxPlayers = 4;
    this->maxPlayers = maxPlayers;
}

// FUNCTION: 0x00A33EB0
ECBase::ECString *CNetLayer::GetSessionName()
{
    return &sessionName;
}

// FUNCTION: 0x00A33EC0
ECBase::ECString &CNetLayer::SetSessionName(const ECBase::ECString &name)
{
    return sessionName = name;
}

// FUNCTION: 0x00A33ED0
int CNetLayer::GetLocalPort()
{
    return internal->GetBoundPort(DAT_00B58E00);
}

// FUNCTION: 0x00A33EE0
int CNetLayer::GetSessionEntryPort(unsigned int index)
{
    return internal->GetEndpointPort(sessionEntries[index].portEndpointId);
}

// FUNCTION: 0x00A33F00
CNetLayerSessionListEntry *CNetLayer::GetSessionListEntry(unsigned int index)
{
    if (index >= sessionEntryCount || sessionEntries[index].endpointId == DAT_00B58DF4)
        return 0;
    return sessionEntries + index;
}

// FUNCTION: 0x00A33F30
int CNetLayer::JoinSession(unsigned int index, int a2, int a3, int a4, ECBase::ECString *password, int seconds, int a7,
                           int a8)
{
    if (joinInProgress != 1)
    {
        if (index < sessionEntryCount)
        {
            CClientExoApp *app = owner;
            app->netHostState = 0;
            joinInProgress = 1;
            hostConnected = 0;
            windowState1 = 0;
            windowState2 = 0;
            field43244 = -1;
            joinPassword = *password;
            joinArg = a7;
            joinResultReady = 0;
            joinResult = 0;
            joinStatus = 0;
            field431e8 = 0;
            joinEndpointId = sessionEntries[index].endpointId;
            joinDeadlineTick = GetTickCount() + seconds * 1000;
            if (joinedSession == 0)
            {
                joinedSession = new CNetLayerSessionInfo();
            }
            joinedSession->AssignFromListEntry(&sessionEntries[index]);
            return 1;
        }
    }
    return 0;
}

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

// FUNCTION: 0x00A340D0
int CNetLayer::GetJoinStatus()
{
    if (IsConnectedToHost() == 0 && joinInProgress == 0)
        return joinStatus;
    return 0;
}

// FUNCTION: 0x00A34100
int CNetLayer::PollJoin()
{
    if (joinInProgress != 0)
    {
        if (joinResultReady == 1)
        {
            return joinResult;
        }
        DWORD now = GetTickCount();
        if (joinDeadlineTick <= now)
        {
            joinResultReady = 0;
            joinResult = 0;
            joinStatus = 7;
        }
        else
        {
            return 2;
        }
    }
    return 0;
}

// FUNCTION: 0x00A34160
int CNetLayer::DisconnectIfConnected()
{
    if (IsConnectedToHost() == 0)
        return 0;
    DisconnectFromHost();
    return 1;
}

// FUNCTION: 0x00A34190
int CNetLayer::DisconnectFromHost()
{
    if (IsConnectedToHost())
    {
        owner->netHostState = 0;
        windows[hostWindowIndex].ReleaseAllFrames();
        hostWindowIndex = -1;
    }
    return 1;
}

// FUNCTION: 0x00A341E0
int CNetLayer::IsHostAddressLocal()
{
    unsigned int id = windows[hostWindowIndex].endpointAddress;
    return internal->IsEndpointAddressLocal(id);
}

// FUNCTION: 0x00A34200
ECBase::ECString *CNetLayer::GetConnectionAddressString(int connectionId)
{
    unsigned int i = 0;
    while (windows[i].inUse != 1 || windows[i].connectionId != connectionId)
    {
        i++;
        if (i >= 4)
            return &g_emptyString;
    }
    return internal->GetEndpointAddressString(windows[i].endpointAddress);
}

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

// FUNCTION: 0x00A342B0
int CNetLayer::BeginResolveHost(ECBase::ECString *host, int seconds)
{
    if (resolvingHost == 1)
        return 0;
    resolvingHost = 1;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = GetTickCount() + seconds * 1000;
    unsigned int pos = host->find(L':', 0);
    if (pos != 0xffffffff)
    {
        internal->BeginResolveHost(host->Left(pos));
    }
    else
    {
        internal->BeginResolveHost(*host);
    }
    return 1;
}

// FUNCTION: 0x00A343A0
int CNetLayer::PollResolveHost(unsigned int *outAddress)
{
    if (resolvingHost == 0)
        return 0;
    unsigned int now = GetTickCount();
    if (resolveDeadlineTick <= now)
    {
        resolveFinished = 1;
        resolveResult = 0;
    }
    if (resolveFinished != 1)
    {
        if (internal->PollResolveHost() == DAT_00B58E2C)
            return 2;
        resolveFinished = 1;
        int r = internal->PollResolveHost();
        resolveResult = r;
        if (r == 1)
            internal->GetResolvedAddress(outAddress);
    }
    return resolveResult;
}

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

// FUNCTION: 0x00A34470
int CNetLayer::Update(unsigned int mask)
{
    int one = 1;
    if (mask == 0x400000)
    {
        if (sessionListingActive == one)
        {
            KeepHostEndpointAlive();
            if (GetTickCount() - lastListingPollTick >= 10000)
            {
                lastListingPollTick = GetTickCount();
                if (historyHostCount > 0 && historyHosts != 0)
                    RegisterListedHostEndpoints(1);
                if (favoriteHostCount > 0 && favoriteHosts != 0)
                    RegisterListedHostEndpoints(2);
                if (buddyHostCount > 0 && buddyHosts != 0)
                    RegisterListedHostEndpoints(3);
            }
        }
        if (joinInProgress == one)
        {
            if (PollJoin() == 0)
                CancelJoin();
        }
    }
    else if (mask == 0x800000)
    {
        if (GetTickCount() - lastEndpointPurgeTick >= 30000)
        {
            lastEndpointPurgeTick = GetTickCount();
            PurgeStaleEndpoints();
        }
    }
    anyWindowHasQueuedOutgoing = 0;
    unsigned int i = 0;
    CNetLayerWindow *w = windows;
    do
    {
        if (w->inUse == one)
        {
            if (w->HasQueuedOutgoing() == one)
                anyWindowHasQueuedOutgoing = one;
            w->Service(mask);
        }
        i = i + one;
        ++w;
    } while (i <= highestWindowIndex);
    return 1;
}

// FUNCTION: 0x00A345A0
int CNetLayer::HasUsedConnection()
{
    unsigned int i = 0;
    CNetLayerWindow *p = windows;
    do
    {
        if (p->inUse == 1)
            return 1;
        ++i;
        ++p;
    } while (i < 4);
    return 0;
}

// FUNCTION: 0x00A345D0
ECBase::ECString *CNetLayer::GetLocalHostAddressString()
{
    return internal->GetLocalHostAddressString();
}

// FUNCTION: 0x00A345E0
unsigned int CNetLayer::GetUdpSocket()
{
    return internal->GetUdpSocket();
}

// FUNCTION: 0x00A345F0
void CNetLayer::ReturnToStartMenu(int value)
{
    startMenuReturnArgument = value;
    owner->ReturnToStartMenu(0);
}

// FUNCTION: 0x00A34610
void CNetLayer::BuildCrc32Table()
{
    for (unsigned int i = 0; i <= 0xff; ++i)
    {
        unsigned int c = i;
        for (int k = 8; k != 0; --k)
        {
            if (c & 1)
                c = (c >> 1) ^ 0xedb88320;
            else
                c = c >> 1;
        }
        crc32Table[i] = c;
    }
}

// FUNCTION: 0x00A34650
unsigned int CNetLayer::ComputeCrc32(unsigned char *data, unsigned int length)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    if (length > 0)
    {
        do
        {
            unsigned int tableValue = crc32Table[(data[i] ^ crc) & 0xff];
            ++i;
            crc = (crc >> 8) ^ tableValue;
        } while (i < length);
    }
    return crc;
}

static inline unsigned short ComputeFrameChecksum(CNetLayer *layer, void *packet, unsigned int length)
{
    const unsigned int skip = DAT_00B58E14;
    return layer->ComputeCrc32(static_cast<unsigned char *>(packet) + skip, length - skip);
}

// FUNCTION: 0x00A346A0
void CNetLayer::StampFrameChecksum(void *packet, unsigned int length)
{
    if (length >= DAT_00B58E10)
    {
        const unsigned short checksum = ComputeFrameChecksum(this, packet, length);
        CNetLayerWindow::FrameHeader *header = CNetLayerWindow::GetFrameHeader(packet);
        header->checksum[0] = checksum >> 8;
        header->checksum[1] = checksum & 0xff;
    }
}

// FUNCTION: 0x00A346D0
int CNetLayer::VerifyFrameChecksum(void *packet, unsigned int length)
{
    if (length < DAT_00B58E10)
        return 0;
    const unsigned short checksum = ComputeFrameChecksum(this, packet, length);
    const CNetLayerWindow::FrameHeader *header = CNetLayerWindow::GetFrameHeader(packet);
    const unsigned short stored = CNetLayerWindow::ReadNetworkWord(header->checksum);
    if (stored == checksum && header->marker == 'R')
        return 1;
    return 0;
}

// FUNCTION: 0x00A34730
int CNetLayer::SendToEndpoint(int endpointId, const void *data, unsigned int length, int kind, int port)
{
    if (endpointId != -1)
        return internal->SendDatagram(endpointId, data, length, kind, port);
    return 0;
}

// FUNCTION: 0x00A34750
int CNetLayer::ConnectTcpSocket(int socketIndex, const ECBase::ECString *host, int port)
{
    return internal->ConnectTcpSocket(socketIndex, host, port);
}

// FUNCTION: 0x00A34760
int CNetLayer::ReceiveTcpSocket(int *socketIndex, char **buffer, int *length)
{
    return internal->ReceiveTcpSocket(socketIndex, buffer, length);
}

// FUNCTION: 0x00A34770
int CNetLayer::SendTcpSocket(int socketIndex, const char *data, int length)
{
    return internal->SendTcpSocket(socketIndex, data, length);
}

// FUNCTION: 0x00A34780
int CNetLayer::CloseTcpSocket(int socketIndex)
{
    return internal->CloseTcpSocket(socketIndex);
}

// FUNCTION: 0x00A34790
int CNetLayer::OpenUdpSocketsIfInitialized(int kind, int a2, int port, int a4)
{
    if (internal != 0)
        return internal->OpenUdpSockets(kind, a2, port, a4);
    return 0;
}

// FUNCTION: 0x00A347B0
int CNetLayer::CloseUdpSocketsIfInitialized(int kind)
{
    if (internal != 0)
        return internal->CloseUdpSockets(kind);
    return 0;
}

// FUNCTION: 0x00A347D0
int CNetLayer::DeliverUnconnectedDatagram(unsigned int endpointId, void *data, unsigned int size)
{
    return owner->DeliverFrame(endpointId, data, size, 1);
}

// FUNCTION: 0x00A347F0
int CNetLayer::AllocateHostConnection()
{
    return AllocateConnection(1, 2, &hostWindowIndex);
}

// FUNCTION: 0x00A34810
void CNetLayer::ProcessDatagrams(unsigned int flush)
{
    unsigned int size = 0;
    void *data;
    unsigned int sender;
    int connIndex;
    if (initialized != 0)
    {
        int r;
        internal->BeginReadDatagrams();
        r = internal->ReadNextDatagram(&sender, &data, &size);
        while (r == 1)
        {
            int found = FindConnectionByEndpoint(sender, &connIndex);
            if (found == 1 && VerifyFrameChecksum(data, size) == 1)
            {
                windows[connIndex].ReceiveFrame(data, size);
            }
            else
            {
                DeliverUnconnectedDatagram(sender, data, size);
            }
            internal->AdvanceDatagramRead();
            r = internal->ReadNextDatagram(&sender, &data, &size);
        }
        internal->EndReadDatagrams();
        unsigned int i = 0;
        do
        {
            if (windows[i].inUse == 1)
            {
                if (flush == 1 && windows[i].hasIncomingFrames == 1)
                {
                    while (windows[i].DeliverNextMessage(1) == 1)
                    {
                    }
                    while (windows[i].DeliverNextMessage(0) == 1)
                    {
                    }
                    windows[i].hasIncomingFrames = 0;
                }
                if (windows[i].ackPending == 1)
                {
                    windows[i].SendFrame(DAT_00B58E1C, 0, 0);
                    windows[i].ackPending = 0;
                }
            }
            ++i;
        } while (i <= highestWindowIndex);
    }
}

// FUNCTION: 0x00A34950
int CNetLayer::Shutdown()
{
    if (initialized == 0)
        return 0;
    if (sessionOpen == 1)
        EndSession();
    CNetLayerWindow *w = windows;
    for (int i = 4; i != 0; --i)
    {
        w->ReleaseAllFrames();
        w++;
    }
    delete bufferPool;
    delete internal;
    initialized = 0;
    return 1;
}

static inline bool AcceptsTargetMinusNine(const CNetLayerPlayerInfo *info)
{
    return info->isGameMaster == 1;
}

// FUNCTION: 0x00A349D0
int CNetLayer::QueueFragmentedMessage(int target, const void *data, unsigned int length, unsigned int flags)
{
    unsigned int fragments = 1;
    unsigned int countLength = length;
    unsigned int available = DAT_00B58E08 - DAT_00B58E10;
    while (countLength > available)
    {
        countLength -= DAT_00B58E08;
        countLength += DAT_00B58E10;
        ++fragments;
    }
    if (fragments == 1)
        return QueueOutgoingMessage(target, data, length, flags);

    // A clear bit 2 selects channel 1.
    unsigned char inverted = ~flags;
    int channel = inverted >> 2;
    if (channel & 1)
        channel = 1;
    else
        channel = 0;
    unsigned char *frame = fragmentFrame;
    unsigned int fragment = 0;
    unsigned int remaining = length;
    while (remaining > 0)
    {
        unsigned int header = DAT_00B58E10;
        memset(frame, 0, header);
        if (fragment == 0)
        {
            if (flags & 0x10)
                frame[7] |= 4;
            if (flags & 0x20)
                frame[7] |= 1;
            frame[7] |= 2;
            unsigned short fragmentCount = fragments;
            frame[8] = fragmentCount >> 8;
            frame[9] = fragmentCount;
        }
        if (channel == 1)
            frame[7] |= 8;
        unsigned int count = DAT_00B58E08 - header;
        if (count > remaining)
            count = remaining;
        if (count > 0)
            memcpy(fragmentFrame + header, static_cast<const char *>(data) + (length - remaining), count);
        header += count;
        remaining -= count;

        for (unsigned int i = 0; i < 4; ++i)
        {
            CNetLayerWindow &window = windows[i];
            const int &player = window.connectionId;
            if (player == target || (player != -2 && ((window.inUse == 1 && target == -1) ||
                                                      (target == -9 && AcceptsTargetMinusNine(GetPlayerInfo(player))))))
            {
                if (fragment == 0)
                {
                    if (channel == 1)
                    {
                        QueueFrame(i, 1, window.frame1, window.frame1Length, 1);
                        window.frame1Length = 0;
                    }
                    else
                    {
                        QueueFrame(i, channel, window.frame0, window.frame0Length, 1);
                        window.frame0Length = 0;
                    }
                    window.StartSendTimer();
                }
                QueueFrame(i, channel, frame, header, 1);
            }
        }
        memset(frame, 0, sizeof(fragmentFrame));
        ++fragment;
    }
    return 1;
}

// FUNCTION: 0x00A34BE0
int CNetLayer::SendDatagram(int endpointId, const void *data, unsigned int length, int kind, int port)
{
    if (length <= DAT_00B58E08)
    {
        return SendToEndpoint(endpointId, data, length, kind, port);
    }
    return 0;
}

// FUNCTION: 0x00A34C00
ECBase::ECString *CNetLayer::GetPlayerPassword()
{
    ECBase::ECString *result = &g_emptyString;
    if (sessionOpen != 0)
        result = &playerPassword;
    return result;
}

// FUNCTION: 0x00A34C20
ECBase::ECString *CNetLayer::GetGameMasterPassword()
{
    ECBase::ECString *result = &g_emptyString;
    if (sessionOpen != 0)
        result = &gameMasterPassword;
    return result;
}

// From
// src/Network/0x00A34C40_CNetLayerSessionListEntry_CNetLayerSessionListEntry.cpp
// FUNCTION: 0x00A34C40
CNetLayerSessionListEntry::~CNetLayerSessionListEntry()
{
    if (sessionInfo)
    {
        delete sessionInfo;
        sessionInfo = 0;
    }
}

// FUNCTION: 0x00A34CC0
int CNetLayer::SendMessage(int targetId, unsigned char *data, unsigned int size, unsigned int flags)
{
    int target = targetId;
    if (targetId == -3)
    {
        if (hostWindowIndex != -1)
            target = windows[hostWindowIndex].connectionId;
        else
            return 0;
    }
    if ((flags & 1) != 0 || size < 0x80)
        return QueueFragmentedMessage(target, data, size, flags);

    ZStream *stream = 0;
    int queued = 0;
    int usingStream = false;
    unsigned int capacity = size + 16;
    int result;
    unsigned char *output;
    unsigned long compressedSize = capacity;
    if (capacity >= sizeof(bufferA))
        output = new unsigned char[capacity];
    else
        output = (unsigned char *)bufferA;

    if (targetId != -2)
    {
        for (unsigned int i = 0; i <= highestWindowIndex; ++i)
        {
            if (windows[i].inUse == 1 && windows[i].connectionId == targetId && windows[i].deflStream != 0)
            {
                flags |= 0x20;
                stream = windows[i].deflStream;
                stream->nextIn = data;
                stream->avail_in = size;
                stream->total_in = 0;
                stream->next_out = (int)(output + 4);
                usingStream = true;
                stream->avail_out = compressedSize;
                stream->total_out = 0;
                result = deflate(stream, 2);
                compressedSize -= stream->avail_out;
                goto compressed;
            }
        }
    }
    result = compress2(output + 4, &compressedSize, data, size, 7);

compressed:
    if (result != 0)
    {
        if (capacity >= sizeof(bufferA))
            delete[] output;
        capacity *= 2;
        compressedSize = capacity;
        if (capacity >= sizeof(bufferA))
            output = new unsigned char[capacity];
        else
            output = (unsigned char *)bufferA;
        if (!usingStream)
        {
            result = compress2(output + 4, &compressedSize, data, size, 7);
        }
        else
        {
            stream->nextIn = data;
            stream->avail_in = size;
            stream->total_in = 0;
            stream->next_out = (int)(output + 4);
            stream->avail_out = compressedSize;
            stream->total_out = 0;
            result = deflate(stream, 2);
            compressedSize -= stream->avail_out;
        }
    }
    if (result == 0)
    {
        output[0] = size;
        output[1] = size >> 8;
        output[2] = size >> 16;
        output[3] = size >> 24;
        queued = QueueFragmentedMessage(target, output, compressedSize + 4, flags | 0x10);
    }

    if (capacity >= sizeof(bufferA))
        delete[] output;
    return queued;
}

// FUNCTION: 0x00A34F00
int CNetLayer::StopSessionListing()
{
    if (sessionListingActive == 0)
        return 0;
    CNetLayerSessionListEntry *entries = sessionEntries;
    sessionListingActive = 0;
    if (entries != 0)
        delete[] entries;
    sessionEntries = 0;
    sessionEntryCount = 0;
    return 1;
}

// FUNCTION: 0x00A34F70
void CNetLayer::ClearSessionList()
{
    if (sessionEntries != 0)
        delete[] sessionEntries;
    sessionEntries = 0;
    sessionEntryCount = 0;
    sessionListingMode = 0;
}

// FUNCTION: 0x00A34FC0
ECBase::ECString *CNetLayer::GetHostAddressPortString()
{
    int idx = hostWindowIndex;
    if (idx == -1)
        return &g_emptyString;
    int active = windows[idx].inUse;
    if (active == 0)
        return &g_emptyString;
    unsigned int endpointId = windows[idx].endpointId;
    if (endpointId == DAT_00B58DF4)
        return &g_emptyString;
    static ECBase::ECString s_text;
    s_text = *internal->GetEndpointAddressString(endpointId);
    int port = internal->GetEndpointPort(endpointId);
    ECBase::ECString::Format(&s_text, L"%ls:%u", s_text.c_str(), port);
    return &g_emptyString;
}

// FUNCTION: 0x00A350B0
int CNetLayer::FormatSessionEntryString(int index, ECBase::ECString *buffer)
{
    CNetLayerSessionListEntry *entry = GetSessionListEntry(index);
    if (entry != 0)
    {
        ECBase::ECString::Format(buffer, L"%ls", entry->displayText.c_str());
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00A35100
int CNetLayer::StartSessionListing(int pageSize, int kind, int *hostAddress, unsigned short hostPort, int value,
                                   unsigned short countA, ECBase::ECString *listA, unsigned short countB,
                                   ECBase::ECString *listB, unsigned short countC, ECBase::ECString *listC)
{
    if (sessionListingActive == 1)
        return 0;
    lastKeepAliveTick = 0;
    lastListingPollTick = 0;
    sessionListingActive = 1;
    sessionListingMode = kind;
    if (kind == 1)
    {
        if (hostAddress == 0)
            return 0;
        CNetLayerInternal *p = internal;
        p->listingHostIpv4Address = *hostAddress;
        p->listingHostPort = hostPort;
    }
    listingValue = value;
    sessionPageSize = pageSize;
    sessionEntryCount = pageSize * 4;
    if (sessionEntries != 0)
    {
        delete[] sessionEntries;
    }
    sessionEntries = new CNetLayerSessionListEntry[sessionEntryCount];
    favoriteHostCount = countA;
    favoriteHosts = listA;
    historyHostCount = countB;
    historyHosts = listB;
    sessionPageFlags[0] = 0;
    sessionPageFlags[1] = 0;
    sessionPageFlags[2] = 0;
    sessionPageFlags[3] = 0;
    pageMarkLimit[0] = 1;
    pageMarkLimit[1] = 1;
    pageMarkLimit[2] = 1;
    pageMarkLimit[3] = 1;
    buddyHostCount = countC;
    buddyHosts = listC;
    PurgeStaleEndpoints();
    return 1;
}

// FUNCTION: 0x00A352D0
int CNetLayer::RegisterListedHostEndpoints(int listKind)
{
    int result = 0;
    ECBase::ECString listName;

    unsigned count;
    ECBase::ECString *list;
    char kind = listKind;
    if (kind == 1)
    {
        if (historyHostCount <= 0)
            goto done;
        listName = "History";
        result = 1;
        count = historyHostCount;
        list = historyHosts;
    }
    else if (kind == 2)
    {
        if (favoriteHostCount <= 0)
            goto done;
        listName = "Favorite";
        result = 1;
        count = favoriteHostCount;
        list = favoriteHosts;
    }
    else
    {
        if (kind != 3 || buddyHostCount <= 0)
            goto done;
        listName = "Buddy";
        result = 1;
        count = buddyHostCount;
        list = buddyHosts;
    }

    if (joinInProgress == 0)
    {
        if (count > 0)
        {
            ECBase::ECString *host = list;
            unsigned remaining = count;
            while (remaining > 0)
            {
                unsigned int *outAddress = static_cast<unsigned int *>(::operator new(0x10));
                void *unused = ::operator new(0x10);
                unsigned outPort;
                int outKind;
                bool failed =
                    internal->ParseAddressString(host->ToNarrow().c_str(), &outKind, outAddress, unused, &outPort) == 0;
                if (!failed)
                {
                    FindOrAddEndpoint(outKind, outAddress, unused, outPort);
                    ::operator delete(outAddress);
                    ::operator delete(unused);
                }
                ++host;
                --remaining;
            }
        }
    }

done:
    return result;
}

// FUNCTION: 0x00A35520
CNetLayer::CNetLayer() : unk43210(0)
{
    joinedSession = 0;
    initialized = 0;
    sessionEntries = 0;
    sessionEntryCount = 0;
    memset(bufferA, 0, sizeof(bufferA));
    memset(bufferB, 0, sizeof(bufferB));
    BuildCrc32Table();
}

// FUNCTION: 0x00A35640
inline CNetLayerPlayerInfo *CNetLayer::GetPlayerInfo(unsigned int index)
{
    if (index <= 4)
        return this->players + index;
    return 0;
}

// FUNCTION: 0x00A35660
inline int CNetLayer::HasSessionListEntries()
{
    if (sessionEntries != 0 && sessionEntries->endpointId != DAT_00B58DF4)
        return 1;
    return 0;
}

// FUNCTION: 0x00A35680
inline int CNetLayer::IsConnectedToHost()
{
    if (hostWindowIndex != -1 && hostConnected != 0)
        return 1;
    return 0;
}

// FUNCTION: 0x00A356A0
inline unsigned int CNetLayer::GetStartMenuReturnArgument()
{
    return startMenuReturnArgument;
}

// FUNCTION: 0x00A356B0
inline void CNetLayer::SetStartMenuReturnArgument(unsigned int value)
{
    startMenuReturnArgument = value;
}

// FUNCTION: 0x00A356C0
inline void CNetLayer::SetSessionEntryMark(unsigned int index, int value)
{
    if (value == 1)
        sessionPageFlags[index / sessionPageSize] = 1;
    sessionEntries[index].mark = value;
}

// FUNCTION: 0x00A35700
inline unsigned int CNetLayer::GetSessionPageFlag(unsigned int page)
{
    return sessionPageFlags[page];
}

// FUNCTION: 0x00A35710
inline unsigned int CNetLayer::vfunction60()
{
    return windowState2;
}

// FUNCTION: 0x00A35720
inline void CNetLayer::vfunction67(unsigned short value)
{
    field43240 = value;
}

// FUNCTION: 0x00A35730
inline unsigned short CNetLayer::vfunction68()
{
    return field43240;
}

// FUNCTION: 0x00A35740
inline unsigned int CNetLayer::HasQueuedOutgoing()
{
    return anyWindowHasQueuedOutgoing;
}

// FUNCTION: 0x00A35750
inline CNetLayerSessionInfo *CNetLayer::GetJoinedSessionInfo()
{
    return joinedSession;
}

// FUNCTION: 0x00A35760
CNetLayer::~CNetLayer()
{
    if (initialized == 1)
        Shutdown();
    if (joinedSession)
    {
        delete joinedSession;
        joinedSession = 0;
    }
}

// FUNCTION: 0x00A35860
CNetLayer *CNetLayer::CreateInstance()
{
    return new CNetLayer();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void CNetLayer::vf65(void *)
{
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
CClientExoApp *CNetLayer::GetOwner()
{
    return owner;
}

// Built at startup (0x00AD47B0) right before CNetLayer::GetHostAddressPortString::s_text (0x00C4BE68).
ECBase::ECString s_netLayerEmptyString(L"");

extern const int DAT_00B58E04;

extern const int DAT_00B58E30;

extern const int DAT_00B58E34;

int g_udpNetworkHandle = DAT_00B58E00;

int DAT_00c4be8c = DAT_00B58E04;

int DAT_00c4be90 = DAT_00B58E30;

int DAT_00c4be94 = DAT_00B58E34;

// FUNCTION: 0x00AD47B0 `dynamic initializer for 's_netLayerEmptyString''

// FUNCTION: 0x00AD47D0 `dynamic initializer for 'g_udpNetworkHandle''

// FUNCTION: 0x00AD47E0 `dynamic initializer for 'DAT_00c4be8c''

// FUNCTION: 0x00AD47F0 `dynamic initializer for 'DAT_00c4be90''

// FUNCTION: 0x00AD4800 `dynamic initializer for 'DAT_00c4be94''

// FUNCTION: 0x00AD9330 `dynamic atexit destructor for 's_netLayerEmptyString''

// FUNCTION: 0x00AD9340 `CNetLayer::GetHostAddressPortString'::`8'::`dynamic atexit destructor for 's_text''
