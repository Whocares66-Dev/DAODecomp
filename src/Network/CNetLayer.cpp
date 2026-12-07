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

extern const unsigned int DAT_00B58DF4;

extern const int DAT_00B58E00;

extern const unsigned int DAT_00B58E08;

extern const unsigned int DAT_00B58E10;

extern const unsigned int DAT_00B58E14;

extern const unsigned char DAT_00B58E1C;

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

static __forceinline unsigned int GetSessionEntryPingReply(CNetLayerSessionListEntry *entries, unsigned int i,
                                                           unsigned int k)
{
    return k < 4 ? entries[i].pingReplyTicks[k] : 0xffffffff;
}

static __forceinline unsigned int GetSessionEntryPingSend(CNetLayerSessionListEntry *entries, unsigned int i,
                                                          unsigned int k)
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

// Network packet/buffer and calendar/timeout constants (GOG .rdata 0x00B58BC4..0x00B58C3F, 124 B).

namespace NetLayerConfig
{
extern const int kMinPacketSize = 0;

extern const int kMaxUdpPayloadSize = 1340;

extern const int kMaxMessageSize = 32000;

extern const int kMaxShortValue = 32767;

extern const int kMinChannelCount = 1;

extern const int kChannelCount = 6;

extern const int kPacketHeaderSize = 12;

extern const int kDefaultProtocolVersion = 1;

extern const int kMinPlayerCount = 1;

extern const int kUdpIpHeaderSize = 28;

extern const int kMinHour = 0;

extern const int kMaxHour = 23;

extern const int kHoursMax = 23;

extern const int kMinMinute = 0;

extern const int kMaxMinute = 59;

extern const int kMinutesMax = 59;

extern const int kMinSecond = 0;

extern const int kSecondsWindow = 56;

extern const int kMaxSecond = 59;

extern const int kMinMillisecond = 0;

extern const int kBaseMillisecond = 0;

extern const int kMaxMillisecond = 999;

extern const int kMonthsPerYear = 12;

extern const int kDaysPerMonth = 28;

extern const int kDaysPerYear = 336;

extern const int kHoursPerDay = 24;

extern const int kMinutesPerHour = 60;

extern const int kMillisecondsPerSecond = 1000;

extern const int kMillisecondsPerMinute = 60000;

extern const int kDefaultPingIntervalMs = 1000;

extern const int kInvalidConnectionResult = -2;

} // namespace NetLayerConfig
extern const unsigned int DAT_00B58E0C;

// FUNCTION: 0x00A32B50
CNetLayerSessionInfo::CNetLayerSessionInfo()
{
    minPlayers = (unsigned char)255;
    maxPlayers = (unsigned char)255;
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
int CNetLayer::Initialize(void *owner)
{
    if (initialized == 1)
        return 0;
    hostConnected = 0;
    windowState1 = 0;
    windowState2 = 0;
    this->owner = static_cast<CClientExoApp *>(owner);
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
        w = (CNetLayerWindow *)((char *)w + 0x950);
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
int CNetLayer::ReceiveDatagram(int kind, int socket, int unused, int consume)
{
    if (initialized == 1)
        return internal->ReceiveDatagram(kind, socket, unused, consume);
    return 0;
}

// FUNCTION: 0x00A330C0
void CNetLayer::SetResolvedHost(void *hostent)
{
    internal->SetResolvedHost(hostent);
}

// FUNCTION: 0x00A330D0
int CNetLayer::DecodeAndDeliverFrame(int sender, void *frame, unsigned int length)
{
    unsigned int len = length;
    unsigned char *out;
    unsigned int size;
    unsigned long decodedLength;
    int usingStream;
    ZStream *stream;
    int result;

    if (len < DAT_00B58E10)
        return 0;
    if ((((unsigned char *)frame)[7] & 4) == 0)
        return owner->DeliverFrame(sender, (unsigned char *)frame + DAT_00B58E10, length - DAT_00B58E10, 0);
    if (length < DAT_00B58E10 + 4)
        return 0;
    {
        unsigned char *p = (unsigned char *)frame + DAT_00B58E10;
        decodedLength = p[0];
        decodedLength += (p[1] << 8);
        decodedLength += (p[2] << 16);
        decodedLength += (p[3] << 24);
        size = decodedLength;
    }
    if (size > 0x100000)
        return 0;
    if (size >= 0x20000)
        out = (unsigned char *)::operator new(size);
    else
        out = (unsigned char *)bufferB;
    if (out == 0)
        return 0;

    usingStream = false;
    stream = 0;
    if ((((unsigned char *)frame)[7] & 1) == 0)
    {
        result = uncompress(out, &decodedLength, (unsigned char *)frame + DAT_00B58E10 + 4, length - DAT_00B58E10 - 4);
    }
    else
    {
        int connection = sender;
        if (connection == -2)
            goto deliver;
        unsigned int i = 0;
        unsigned int limit = highestWindowIndex;
        CNetLayerWindow *window = windows;
        do
        {
            if (window->inUse == 1 && window->connectionId == connection && window->inflStream != 0)
            {
                stream = windows[i].inflStream;
                stream->nextIn = static_cast<unsigned char *>(frame) + DAT_00B58E10 + 4;
                stream->avail_in = length - DAT_00B58E10 - 4;
                usingStream = true;
                stream->total_in = 0;
                stream->next_out = (int)out;
                stream->avail_out = size;
                stream->total_out = 0;
                result = inflate(stream, 2);
                size = size - stream->avail_out;
                goto decoded;
            }
            i = i + 1;
            ++window;
        } while (i <= limit);
        goto deliver;
    }
decoded:
    if (result != 0)
    {
        if (size >= 0x20000)
            ::operator delete(out);
        size = size * 2;
        decodedLength = size;
        if (size >= 0x20000)
            out = (unsigned char *)::operator new(size);
        else
            out = (unsigned char *)bufferB;
        if (out != 0)
        {
            if (!usingStream)
            {
                result = uncompress(out, &decodedLength, (unsigned char *)frame + DAT_00B58E10 + 4,
                                    length - DAT_00B58E10 - 4);
            }
            else
            {
                stream->nextIn = static_cast<unsigned char *>(frame) + DAT_00B58E10 + 4;
                stream->avail_in = length - DAT_00B58E10 - 4;
                stream->total_in = 0;
                stream->next_out = (int)out;
                stream->avail_out = size;
                stream->total_out = 0;
                result = inflate(stream, 2);
                size = size - stream->avail_out;
            }
            if (result == 0)
                goto deliver;
            if (size >= 0x20000)
                ::operator delete(out);
        }
        return 0;
    }
deliver:
    result = owner->DeliverFrame(sender, out, decodedLength, 0);
    if (size >= 0x20000)
        ::operator delete(out);
    return result;
}

// FUNCTION: 0x00A33370
int CNetLayer::QueueFrame(int connection, int channel, void *frame, unsigned int length, int flags)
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
int CNetLayer::QueueOutgoingMessage(int target, void *data, unsigned int size, unsigned int flags)
{
    unsigned int i = 0;
    unsigned int *puVar6 = (unsigned int *)&windows[0].connectionId;
    do
    {
        unsigned int uVar7 = *puVar6;
        if (uVar7 == (unsigned int)target ||
            (uVar7 != 0xfffffffe &&
             ((puVar6[-1] == 1 && target == -1) ||
              (target == -9 && ((CNetLayerPlayerInfo *)GetPlayerInfo(uVar7))->isGameMaster == 1))))
        {
            int channel;
            unsigned char *frame;
            unsigned int len;
            if ((flags & 4) != 0)
            {
                channel = 0;
                frame = (unsigned char *)(puVar6 + 0x66);
                len = puVar6[0x246];
            }
            else
            {
                channel = 1;
                frame = (unsigned char *)(puVar6 + 0x156);
                len = puVar6[0x247];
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
                    hdr[11] = (unsigned char)size;
                    if (size > 0xffff)
                    {
                        hdr[7] |= 0x80;
                        hdr[10] = (unsigned char)(size >> 8);
                        hdr[12] = (unsigned char)(size >> 24);
                        hdr[13] = (unsigned char)(size >> 16);
                    }
                    else
                    {
                        hdr[7] &= 0x7f;
                        hdr[10] = (unsigned char)(size >> 8);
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
                    memcpy(frame + len, (unsigned char *)data + (size - remaining), chunk);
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
                ((CNetLayerWindow *)((char *)puVar6 - 0xc))->StartSendTimer();
            }
            if (channel == 1)
            {
                puVar6[0x247] = len;
            }
            else
            {
                puVar6[0x246] = len;
            }
        }
        i++;
        puVar6 += 0x254;
    } while (i < 4);
    return 1;
}

// FUNCTION: 0x00A336D0
int CNetLayer::PurgeStaleEndpoints()
{
    internal->ClearEndpointPins();
    int *w = (int *)((char *)this + 0x20);
    int n = 4;
    do
    {
        if (w[-2] == 1)
        {
            internal->SetEndpointPin(w[0], 1);
            internal->SetEndpointPin(w[1], 1);
        }
        w += 0x254;
        n = n - 1;
    } while (n != 0);
    internal->PurgeIdleEndpoints(0x1e);
    return n + 1;
}

// FUNCTION: 0x00A33730
int CNetLayer::FindConnectionByEndpoint(int endpointId, int *outIndex)
{
    unsigned int i = 0;
    while (!(windows[i].inUse == 1 && windows[i].endpointId == endpointId))
    {
        i = i + 1;
        if (i >= 4)
        {
            return 0;
        }
    }
    *outIndex = (int)i;
    return 1;
}

// FUNCTION: 0x00A33770
int CNetLayer::FindActiveConnection(int id, int *outIndex)
{
    unsigned int i = 0;
    int *p = &windows[0].connectionId;
    do
    {
        if (p[-1] == 1 && *p == id)
        {
            *outIndex = i;
            return 1;
        }
        i++;
        p = (int *)((char *)p + 0x950);
    } while (i < 4);
    return 0;
}

// FUNCTION: 0x00A337B0
int CNetLayer::GetPlayerEndpointId(int playerIndex, int *outEndpointId)
{
    if (players[playerIndex].inUse != 0)
    {
        unsigned int w = players[playerIndex].windowIndex;
        if (windows[w].inUse != 0)
        {
            *outEndpointId = windows[w].endpointId;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00A337F0
int CNetLayer::AllocateConnection(int idA, int idB, int *outIndex)
{
    int freeIndex = -1;
    for (unsigned int i = 0; i < 4; ++i)
    {
        CNetLayerWindow *w = &windows[i];
        if (w->inUse == 1 && w->endpointId == idB && w->endpointAddress == idA)
        {
            *outIndex = i;
            return 1;
        }
        if (freeIndex == -1 && w->inUse == 0)
            freeIndex = i;
    }
    if (freeIndex != -1)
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
        if (highestWindowIndex < (unsigned int)freeIndex)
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
void *CNetLayer::GetLocalAddressString(int kind, unsigned int index)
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
int CNetLayer::StartSession(void *name, unsigned int maxPlayers)
{
    if (sessionOpen == 1)
        return 0;
    sessionOpen = 1;
    sessionName = *static_cast<const ECBase::ECString *>(name);
    playerPassword.Assign(L"");
    gameMasterPassword.Assign(L"");
    this->maxPlayers = maxPlayers;
    if (maxPlayers > 4)
        this->maxPlayers = 4;
    return 1;
}

static __forceinline bool StringNotEqual(ECBase::ECString &lhs, const ECBase::ECString &rhs)
{
    return lhs.operator!=(const_cast<ECBase::ECString *>(&rhs));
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
    char buf[16];
    unsigned int *local = (unsigned int *)buf;
    if (GetTickCount() - lastKeepAliveTick >= 3000)
    {
        if (joinInProgress == 0)
        {
            if (sessionListingMode == 1)
            {
                CNetLayerInternal *pi = internal;
                local[0] = pi->listingHostIpv4Address;
                FindOrAddEndpoint(DAT_00B58E00, &local[0], 0, pi->listingHostPort);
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
        unsigned int k = 0;
        sessionEntries[index].pingStarted = 1;
        for (k = 0; k < 4; k++)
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
        int d;
        if (GetSessionEntryPingReply(sessionEntries, index, k) < GetSessionEntryPingSend(sessionEntries, index, k))
            d = 10;
        else
            d = GetSessionEntryPingReply(sessionEntries, index, k) - GetSessionEntryPingSend(sessionEntries, index, k);
        CNetLayerSessionListEntry *e = &sessionEntries[index];
        e->pingTotal += d;
        e->pingCount += 1;
        SetSessionEntryMark(index, 1);
    }

clear:
    for (int j = 0; j < 4; j++)
    {
        if ((unsigned int)j < 4)
            sessionEntries[index].pingSendTicks[j] = 0xffffffff;
        if ((unsigned int)j < 4)
            sessionEntries[index].pingReplyTicks[j] = 0xffffffff;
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
            if ((unsigned int)sessionEntries[i].endpointId != DAT_00B58DF4)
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
    return internal->GetEndpointAddress(endpointId, outKind, (void **)outAddress, (void *)unused, outPort);
}

// FUNCTION: 0x00A33E00
int CNetLayer::FindOrAddEndpoint(int kind, void *address, int flags, unsigned int port)
{
    int result = internal->FindOrAddEndpoint(kind, address, flags, port);
    if ((unsigned int)result == DAT_00B58DF4)
    {
        PurgeStaleEndpoints();
        result = internal->FindOrAddEndpoint(kind, address, flags, port);
    }
    return result;
}

// FUNCTION: 0x00A33E50
int CNetLayer::ParseAddressString(char *text, int *outKind, unsigned int *outAddress, void *arg4, unsigned int *outPort)
{
    return internal->ParseAddressString(text, outKind, outAddress, arg4, outPort);
}

// FUNCTION: 0x00A33E60
void CNetLayer::QueueReceivedDatagram(void *data, unsigned int size)
{
    internal->QueueReceivedDatagram(data, size, 0);
}

// FUNCTION: 0x00A33E80
unsigned int CNetLayer::GetMaxPlayers()
{
    return (unsigned int)(maxPlayers);
}

// FUNCTION: 0x00A33E90
void CNetLayer::SetMaxPlayers(unsigned int maxPlayers)
{
    if (maxPlayers >= 4)
        maxPlayers = 4;
    this->maxPlayers = maxPlayers;
}

// FUNCTION: 0x00A33EB0
void *CNetLayer::GetSessionName()
{
    return (void *)(&sessionName);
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
void *CNetLayer::GetSessionListEntry(unsigned int index)
{
    if (index >= sessionEntryCount || (unsigned int)sessionEntries[index].endpointId == DAT_00B58DF4)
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
void *CNetLayer::GetConnectionAddressString(int connectionId)
{
    unsigned int i = 0;
    while (windows[i].inUse != 1 || windows[i].connectionId != connectionId)
    {
        i++;
        if (i >= 4)
            return (void *)&g_emptyString;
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
int CNetLayer::BeginResolveHost(void *host, int seconds)
{
    if (resolvingHost == 1)
        return 0;
    resolvingHost = 1;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = GetTickCount() + seconds * 1000;
    unsigned int pos = ((ECBase::ECString *)host)->find(L':', 0);
    if (pos != 0xffffffff)
    {
        internal->BeginResolveHost(((ECBase::ECString *)host)->Left(pos));
    }
    else
    {
        internal->BeginResolveHost(*(ECBase::ECString *)host);
    }
    return 1;
}

// FUNCTION: 0x00A343A0
int CNetLayer::PollResolveHost(void *outAddress)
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
            internal->GetResolvedAddress((unsigned int *)outAddress);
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
        w = (CNetLayerWindow *)((char *)w + 0x950);
    } while (i <= highestWindowIndex);
    return 1;
}

// FUNCTION: 0x00A345A0
int CNetLayer::HasUsedConnection()
{
    unsigned int i = 0;
    int *p = &windows[0].inUse;
    do
    {
        if (*p == 1)
            return 1;
        ++i;
        p = (int *)((char *)p + 0x950);
    } while (i < 4);
    return 0;
}

// FUNCTION: 0x00A345D0
void *CNetLayer::GetLocalHostAddressString()
{
    return internal->GetLocalHostAddressString();
}

// FUNCTION: 0x00A345E0
int *CNetLayer::GetUdpSocket()
{
    return reinterpret_cast<int *>(internal->GetUdpSocket());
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
unsigned int CNetLayer::ComputeCrc32(void *data, unsigned int length)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    if (!(length <= 0))
    {
        const unsigned char *p = (const unsigned char *)data;
        do
        {
            unsigned int t = crc32Table[(p[i] ^ crc) & 0xff];
            ++i;
            crc = (crc >> 8) ^ t;
        } while (i < length);
    }
    return crc;
}

// FUNCTION: 0x00A346A0
void CNetLayer::StampFrameChecksum(void *packet, unsigned int length)
{
    if (length >= DAT_00B58E10)
    {
        unsigned int skip = DAT_00B58E14;
        unsigned int crc = ComputeCrc32((char *)packet + skip, length - skip);
        unsigned short v = (unsigned short)crc;
        ((unsigned char *)packet)[1] = (unsigned char)(v >> 8);
        ((unsigned char *)packet)[2] = (unsigned char)v;
    }
}

// FUNCTION: 0x00A346D0
int CNetLayer::VerifyFrameChecksum(void *packet, unsigned int length)
{
    if (length < DAT_00B58E10)
        return 0;
    unsigned int crc = ComputeCrc32((char *)packet + DAT_00B58E14, length - DAT_00B58E14);
    unsigned short stored = (unsigned short)(((unsigned char *)packet)[1] * 0x100 + ((unsigned char *)packet)[2]);
    if (stored == (unsigned short)crc && *(char *)packet == 'R')
        return 1;
    return 0;
}

// FUNCTION: 0x00A34730
int CNetLayer::SendToEndpoint(int endpointId, void *data, unsigned int length, int kind, int port)
{
    if (endpointId != -1)
        return internal->SendDatagram(endpointId, data, length, kind, (unsigned short)port);
    return 0;
}

// FUNCTION: 0x00A34750
int CNetLayer::ConnectTcpSocket(int socketIndex, void *host, int port)
{
    return internal->ConnectTcpSocket(socketIndex, host, port);
}

// FUNCTION: 0x00A34760
int CNetLayer::ReceiveTcpSocket(void *socketIndex, void *buffer, void *length)
{
    return internal->ReceiveTcpSocket(static_cast<int *>(socketIndex), static_cast<char **>(buffer),
                                      static_cast<int *>(length));
}

// FUNCTION: 0x00A34770
int CNetLayer::SendTcpSocket(int socketIndex, void *data, int length)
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
    CNetLayerBufferPool *p = bufferPool;
    if (p != 0)
    {
        p->~CNetLayerBufferPool();
        ::operator delete(p);
    }
    CNetLayerInternal *q = internal;
    if (q != 0)
    {
        q->~CNetLayerInternal();
        ::operator delete(q);
    }
    initialized = 0;
    return 1;
}

static inline bool AcceptsTargetMinusNine(const CNetLayerPlayerInfo *info)
{
    return info->isGameMaster == 1;
}

// FUNCTION: 0x00A349D0
int CNetLayer::QueueFragmentedMessage(int target, void *data, unsigned int length, unsigned int flags)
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
    unsigned char inverted = static_cast<unsigned char>(~flags);
    int channel = inverted >> 2;
    if (channel & 1)
        channel = 1;
    else
        channel = 0;
    unsigned char *frame = reinterpret_cast<unsigned char *>(pad_42D54);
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
            frame[8] = static_cast<unsigned char>(static_cast<unsigned short>(fragments) >> 8);
            frame[9] = static_cast<unsigned char>(fragments);
        }
        if (channel == 1)
            frame[7] |= 8;
        unsigned int count = DAT_00B58E08 - header;
        if (count > remaining)
            count = remaining;
        if (count > 0)
            memcpy(pad_42D54 + header, static_cast<char *>(data) + (length - remaining), count);
        header += count;
        remaining -= count;

        for (unsigned int i = 0; i < 4; ++i)
        {
            CNetLayerWindow &window = windows[i];
            const int &player = window.connectionId;
            if (player == target ||
                (player != -2 &&
                 ((window.inUse == 1 && target == -1) ||
                  (target == -9 && AcceptsTargetMinusNine(static_cast<CNetLayerPlayerInfo *>(GetPlayerInfo(player)))))))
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
        memset(frame, 0, sizeof(pad_42D54));
        ++fragment;
    }
    return 1;
}

// FUNCTION: 0x00A34BE0
int CNetLayer::SendDatagram(int endpointId, void *data, unsigned int length, int kind, int port)
{
    if (length <= DAT_00B58E08)
    {
        length = length;
        return SendToEndpoint(endpointId, data, length, kind, port);
    }
    return 0;
}

// FUNCTION: 0x00A34C00
void *CNetLayer::GetPlayerPassword()
{
    ECBase::ECString *result = &g_emptyString;
    if (sessionOpen != 0)
        result = &playerPassword;
    return result;
}

// FUNCTION: 0x00A34C20
void *CNetLayer::GetGameMasterPassword()
{
    void *result = &g_emptyString;
    if (sessionOpen != 0)
        result = &gameMasterPassword;
    return result;
}

// From
// src/Network/0x00A34C40_CNetLayerSessionListEntry_CNetLayerSessionListEntry.cpp
// FUNCTION: 0x00A34C40
CNetLayerSessionListEntry::~CNetLayerSessionListEntry()
{
    CNetLayerSessionInfo *info = sessionInfo;
    if (info != 0)
    {
        info->~CNetLayerSessionInfo();
        ::operator delete(info);
        sessionInfo = 0;
    }
}

// FUNCTION: 0x00A34CC0
int CNetLayer::SendMessage(int targetId, void *data, unsigned int size, unsigned int flags)
{
    int local10 = targetId;
    if (targetId == -3)
    {
        if (hostWindowIndex != -1)
            local10 = windows[hostWindowIndex].connectionId;
        else
            return 0;
    }
    if ((flags & 1) != 0 || size < 0x80)
        return QueueFragmentedMessage(local10, data, size, flags);
    unsigned int sourceLen = size;

    ZStream *strm = 0;
    int local4 = 0;
    int bVar1 = 0;
    unsigned int local14 = size + 0x10;
    int iVar3;
    unsigned char *p;
    size = local14;
    if (local14 >= 0x20000)
        p = (unsigned char *)::operator new(local14);
    else
        p = (unsigned char *)bufferA;

    if (targetId != -2)
    {
        unsigned int idx = 0;
        for (; idx <= highestWindowIndex; ++idx)
        {
            if (windows[idx].inUse == 1 && windows[idx].connectionId == targetId && windows[idx].deflStream != 0)
            {
                flags = flags | 0x20;
                strm = windows[idx].deflStream;
                strm->nextIn = static_cast<unsigned char *>(data);
                strm->avail_in = sourceLen;
                strm->total_in = 0;
                strm->next_out = (int)(p + 4);
                bVar1 = 1;
                strm->avail_out = size;
                strm->total_out = 0;
                iVar3 = deflate(strm, 2);
                size = size - strm->avail_out;
                goto LAB_end1;
            }
        }
    }
    iVar3 = compress2(p + 4, (unsigned long *)&size, (const unsigned char *)data, sourceLen, 7);

LAB_end1:
    if (iVar3 != 0)
    {
        if (local14 >= 0x20000)
            ::operator delete(p);
        local14 = local14 * 2;
        size = local14;
        if (local14 >= 0x20000)
            p = (unsigned char *)::operator new(local14);
        else
            p = (unsigned char *)bufferA;
        if (!bVar1)
        {
            iVar3 = compress2(p + 4, (unsigned long *)&size, (const unsigned char *)data, sourceLen, 7);
        }
        else
        {
            strm->nextIn = static_cast<unsigned char *>(data);
            strm->avail_in = sourceLen;
            strm->total_in = 0;
            strm->next_out = (int)(p + 4);
            strm->avail_out = size;
            strm->total_out = 0;
            iVar3 = deflate(strm, 2);
            size = size - strm->avail_out;
        }
        if (iVar3 != 0)
            goto LAB_end2;
    }
    p[0] = (unsigned char)sourceLen;
    p[1] = (unsigned char)(sourceLen >> 8);
    p[2] = (unsigned char)(sourceLen >> 0x10);
    p[3] = (unsigned char)(sourceLen >> 0x18);
    local4 = QueueFragmentedMessage(local10, p, size + 4, flags | 0x10);

LAB_end2:
    if (local14 >= 0x20000)
        ::operator delete(p);
    return local4;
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
void *CNetLayer::GetHostAddressPortString()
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
    s_text = *(ECBase::ECString *)internal->GetEndpointAddressString(endpointId);
    int port = internal->GetEndpointPort(endpointId);
    ECBase::ECString::Format(&s_text, L"%ls:%u", s_text.c_str(), port);
    return &g_emptyString;
}

// FUNCTION: 0x00A350B0
int CNetLayer::FormatSessionEntryString(int index, void *buffer)
{
    CNetLayerSessionListEntry *entry = (CNetLayerSessionListEntry *)GetSessionListEntry(index);
    if (entry != 0)
    {
        ECBase::ECString::Format(buffer, L"%ls", entry->displayText.c_str());
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00A35100
int CNetLayer::StartSessionListing(int pageSize, int kind, void *hostAddress, unsigned short hostPort, int value,
                                   unsigned short countA, void *listA, unsigned short countB, void *listB,
                                   unsigned short countC, void *listC)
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
        p->listingHostIpv4Address = *(int *)hostAddress;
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
    struct
    {
        int result;
        ECBase::ECString *list;
        unsigned count;
    } state;
    state.result = 0;
    struct
    {
        unsigned outPort;
        int outKind;
        ECBase::ECString name;
    } parsed;

    unsigned count;
    ECBase::ECString *list;
    if ((char)listKind == 1)
    {
        if (!(historyHostCount > 0))
            goto done;
        {
            ECBase::ECString temp("History");
            parsed.name = temp;
        }
        state.result = 1;
        count = historyHostCount;
        list = (ECBase::ECString *)(historyHosts);
    }
    else if ((char)listKind == 2)
    {
        if (!(favoriteHostCount > 0))
            goto done;
        {
            ECBase::ECString temp("Favorite");
            parsed.name = temp;
        }
        state.result = 1;
        count = favoriteHostCount;
        list = (ECBase::ECString *)(favoriteHosts);
    }
    else
    {
        if ((char)listKind != 3 || !(buddyHostCount > 0))
            goto done;
        {
            ECBase::ECString temp("Buddy");
            parsed.name = temp;
        }
        state.result = 1;
        count = buddyHostCount;
        list = (ECBase::ECString *)(buddyHosts);
    }

    if (joinInProgress == 0)
    {
        if (count > 0)
        {
            state.list = list;
            state.count = count;
            while (state.count > 0)
            {
                unsigned int *outAddress = (unsigned int *)::operator new(0x10);
                void *unused = ::operator new(0x10);
                bool failed = internal->ParseAddressString((char *)state.list->ToNarrow().c_str(), &parsed.outKind,
                                                           outAddress, unused, &parsed.outPort) == 0;
                if (!failed)
                {
                    FindOrAddEndpoint(parsed.outKind, outAddress, (int)unused, parsed.outPort);
                    ::operator delete(outAddress);
                    ::operator delete(unused);
                }
                state.list = (ECBase::ECString *)((char *)state.list + 0x1c);
                --state.count;
            }
        }
    }

done:
    return state.result;
}

// FUNCTION: 0x00A35520
CNetLayer::CNetLayer() : unk43210(0)
{
    joinedSession = 0;
    initialized = 0;
    sessionEntries = 0;
    sessionEntryCount = 0;
    memset(bufferA, 0, 0x20000);
    memset(bufferB, 0, 0x20000);
    BuildCrc32Table();
}

// FUNCTION: 0x00A35640
inline void *CNetLayer::GetPlayerInfo(unsigned int index)
{
    if (index <= 4)
        return this->players + index;
    return 0;
}

// FUNCTION: 0x00A35660
inline int CNetLayer::HasSessionListEntries()
{
    if (sessionEntries != 0 && (unsigned int)sessionEntries->endpointId != DAT_00B58DF4)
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
    return (unsigned int)(startMenuReturnArgument);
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
    return (unsigned int)(windowState2);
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
    return (unsigned int)(anyWindowHasQueuedOutgoing);
}

// FUNCTION: 0x00A35750
inline void *CNetLayer::GetJoinedSessionInfo()
{
    return (void *)(joinedSession);
}

// FUNCTION: 0x00A35760
CNetLayer::~CNetLayer()
{
    if (initialized == 1)
        Shutdown();
    CNetLayerSessionInfo *info = joinedSession;
    if (info != 0)
    {
        info->CNetLayerSessionInfo::~CNetLayerSessionInfo();
        operator delete(info);
        joinedSession = 0;
    }
}

// FUNCTION: 0x00A35860
void *CNetLayer::CreateInstance()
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
