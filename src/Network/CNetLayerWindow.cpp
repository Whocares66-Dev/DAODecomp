// The original translation unit of CNetLayerWindow + CNetLayerIdQueue (0x00A417C0..0x00A42E60).

#include "CNetLayerWindow.h"
#include <windows.h>
#include "CNetLayer.h"
#include "CNetLayerBufferPool.h"
#include "ZStream.h"
#include <list>
#include <string.h>

extern "C" unsigned long __stdcall GetTickCount(); // called through the import thunk 0x0041E870, not dllimport

extern const int DAT_00B588F0;

extern "C" int __cdecl deflateInit_(void *strm, int level, const char *version, int stream_size);

extern "C" int __cdecl deflateReset(void *strm);

extern "C" int __cdecl inflateInit_(void *strm, const char *version, int stream_size);

extern "C" int __cdecl inflateReset(void *strm);

extern const int DAT_00B588B4;

extern const unsigned int DAT_00B58DF4;
extern const int DAT_00B588C0;
extern const int DAT_00B588C4;
extern const int DAT_00B58904;
extern const unsigned short DAT_00B58EA8;
extern const unsigned int DAT_00B58E08;
extern const unsigned int DAT_00B58E10;
extern const unsigned int DAT_00B58E18;
extern const unsigned char DAT_00B58E1C;
extern const unsigned int DAT_00B58E20;

typedef ECBase::ECList<unsigned short>::Cursor ReceiveCursor;
template __declspec(noinline) __declspec(nothrow) std::pair<std::list<unsigned short>::iterator, bool>::pair();

void __cdecl Free(void *p);

extern "C" int __cdecl deflateEnd(void *strm);

extern "C" int __cdecl inflateEnd(void *strm);

template <> inline __declspec(noinline) void std::list<unsigned short>::push_back(const unsigned short &val)
{
    _Insert(end(), val);
}
#include "CNetLayerIdQueue.h"

// FUNCTION: 0x00A417C0
void CNetLayerWindow::ResetCompressionStreams()
{
    if (deflStream == 0)
    {
        deflStream = (ZStream *)::operator new(0x38);
        deflStream->nextIn = 0;
        deflStream->zalloc = 0;
        deflStream->zfree = 0;
        if (deflateInit_(deflStream, DAT_00B588F0, "1.2.3", 0x38) != 0)
        {
            ::operator delete(deflStream);
            deflStream = 0;
        }
    }
    else
    {
        if (deflateReset(deflStream) != 0)
        {
            ::operator delete(deflStream);
            deflStream = 0;
        }
    }

    if (inflStream == 0)
    {
        inflStream = (ZStream *)::operator new(0x38);
        inflStream->nextIn = 0;
        inflStream->zalloc = 0;
        inflStream->zfree = 0;
        if (inflateInit_(inflStream, "1.2.3", 0x38) != 0)
        {
            ::operator delete(inflStream);
            inflStream = 0;
        }
    }
    else
    {
        if (inflateReset(inflStream) != 0)
        {
            ::operator delete(inflStream);
            inflStream = 0;
        }
    }
}

// FUNCTION: 0x00A418C0
int CNetLayerWindow::IsInWrappedRange(unsigned int lo, unsigned int x, unsigned int hi)
{
    int result;
    int &out = result;
    if (((lo > x) || (x >= hi)) && ((hi >= lo) || (lo > x)) && ((x >= hi) || (hi >= lo)))
    {
        out = 0;
        return result;
    }
    out = 1;
    return result;
}

// FUNCTION: 0x00A41900
void CNetLayerWindow::StartIdleTimer()
{
    idleTimerActive = 1;
    unsigned int now = GetTickCount();
    idleTimerStart = now;
    unsigned __int64 sum = (unsigned __int64)(unsigned int)idleTimeout + (unsigned __int64)now;
    unsigned int hi = (unsigned int)(sum >> 32);
    unsigned int lo = (unsigned int)sum;
    if (hi != 0)
    {
        idleDeadline = 0xffffffffu;
    }
    else if (lo > 0xffffdfffu)
    {
        idleDeadline = 0xffffffffu;
    }
    else
    {
        idleDeadline = idleTimeout + now;
    }
}

// FUNCTION: 0x00A41950
int CNetLayerWindow::IsBeforeIdleDeadline(unsigned int now)
{
    if (idleTimerActive == 0)
        return 1;
    return now < idleDeadline;
}

// FUNCTION: 0x00A41970
void CNetLayerWindow::StartAckTimer()
{
    ackTimerActive = 1;
    ackDeadline = GetTickCount() + ackInterval;
    if (ackDeadline > 0xffffdfffu)
        ackDeadline = 0;
}

// FUNCTION: 0x00A419A0
int CNetLayerWindow::IsAckTimerExpired(unsigned int now)
{
    int r = 1;
    if (ackTimerActive != 1 || now <= ackDeadline)
        r = 0;
    return r;
}

// FUNCTION: 0x00A419C0
void CNetLayerWindow::StartSendTimer()
{
    sendTimerActive = 1;
    DWORD t = GetTickCount();
    sendDeadline = t + sendInterval;
    if (sendDeadline > 0xffffdfffu)
        sendDeadline = 0;
}

// FUNCTION: 0x00A419F0
void CNetLayerWindow::StartSlotTimer(unsigned int slot)
{
    if (slot < windowSize)
    {
        slotTimerActive[slot] = 1;
        slotDeadlines[slot] = GetTickCount() + resendTimeout;
        if (slotDeadlines[slot] > 0xffffdfffu)
            slotDeadlines[slot] = 0;
    }
}

// FUNCTION: 0x00A41A40
int CNetLayerWindow::IsSlotTimerExpired(unsigned int slot, unsigned int now)
{
    if (slot < windowSize && slotTimerActive[slot] == 1 && now > slotDeadlines[slot])
        return 1;
    return 0;
}

// FUNCTION: 0x00A41A70
void CNetLayerWindow::ShrinkWindow()
{
    unsigned int size = windowSize;
    if (size <= 4)
    {
        if (shrinkPending == 1)
        {
            shrinkPending = 0;
        }
        if (windowSize <= 4)
        {
            return;
        }
    }
    if (shrinkPending == 1)
    {
        unsigned int start = unk1C;
        unsigned int cur = start;
        unsigned int count = 0;
        while (cur != unk20)
        {
            cur++;
            count++;
            if (cur > 0xffff)
            {
                cur = 0;
            }
        }
        if (count <= (size >> 1))
        {
            unsigned int i = unk1C;
            if (i != unk20)
            {
                do
                {
                    unsigned int idx = i % windowSize;
                    if (idx >= (windowSize >> 1))
                    {
                        slotFrameIds[idx - (windowSize >> 1)] = slotFrameIds[idx];
                        slotTimerActive[idx - (windowSize >> 1)] = slotTimerActive[idx];
                        slotDeadlines[idx - (windowSize >> 1)] = slotDeadlines[idx];
                        slotFrameIds[idx] = 0;
                        slotTimerActive[idx] = 0;
                        slotDeadlines[idx] = 0;
                    }
                    i++;
                    if (i > 0xffff)
                    {
                        i = 0;
                    }
                } while (i != unk20);
            }
            windowSize = windowSize >> 1;
            shrinkPending = 0;
        }
    }
}

// FUNCTION: 0x00A41B70
void CNetLayerWindow::GrowWindow()
{
    if (windowSize < 0x10)
        windowSize = windowSize * 2;
}

// FUNCTION: 0x00A41B90
void CNetLayerWindow::Reset(void *netLayer)
{
    layer = (CNetLayer *)netLayer;
    inUse = 0;
    averagePingMs = 100;
    connectionId = DAT_00B588B4;
    endpointId = DAT_00B58DF4;
    endpointAddress = DAT_00B58DF4;
    unk20 = 0;
    unk28 = 0x10;
    unk1C = 0;
    unk2C = 0;
    expectedRecvSeq = 0;
    unk30 = 1;
    resendTimeout = 0xdac;
    ackInterval = 0x7d0;
    sendInterval = 0x1f4;
    idleTimeout = 0xea60;
    hasIncomingFrames = 0;
    ackPending = 0;
    for (int i = 0; i < 16; ++i)
    {
        slotFrameIds[i] = 0;
        slotTimerActive[i] = 0;
        slotDeadlines[i] = 0;
        d104[i] = 0;
        e124[i] = 0;
    }
    frame0Length = 0;
    frame1Length = 0;
    flushCount = 0;
    StartSendTimer();
    StartAckTimer();
    StartIdleTimer();
    unk934 = 0;
    resendCount = 0;
    shrinkPending = 0;
    windowSize = 0x10;
    recvWindowSize = 0x10;
    unk0 = 1;
}

// FUNCTION: 0x00A41C90
int CNetLayerWindow::FlushQueuedFrames()
{
    layer->QueueFrame(connectionId, 1, &frame1, frame1Length, 1);
    unsigned int flags = flushCount;
    frame1Length = 0;
    if ((flags & 7) == 0)
    {
        layer->QueueFrame(connectionId, 0, &frame0, frame0Length, 1);
        frame0Length = 0;
    }
    flushCount = flushCount + 1;
    StartSendTimer();
    return 1;
}

// FUNCTION: 0x00A41D00
void CNetLayerWindow::SendFrame(unsigned char type, unsigned short sequence, unsigned short frameBufferId)
{
    void *payload;
    unsigned int size = 0;
    unsigned int aux;
    unsigned char t = type;
    unsigned int kind = t;
    if (kind == DAT_00B58E18)
    {
        layer->bufferPool->GetData(frameBufferId, &payload, &size, &aux, (unsigned short *)&type, true);
    }
    else
    {
        payload = ::operator new(DAT_00B58E10);
        if (payload == 0)
        {
            return;
        }
        size = DAT_00B58E10;
        memset(payload, 0, size);
    }
    if (payload != 0 && size > 0)
    {

        ((unsigned char *)payload)[7] = ((unsigned char *)payload)[7] ^
                                        ((((!primaryQueue.ids.empty()) << 6) ^ ((unsigned char *)payload)[7]) & 0x40);
        static_cast<FrameHeader *>(payload)->type = t;
        unsigned char *bytes = (unsigned char *)payload;
        bytes[3] = (unsigned char)(sequence >> 8);
        bytes[4] = (unsigned char)sequence;
        unsigned short dec = (unsigned short)(expectedRecvSeq - 1);
        bytes = (unsigned char *)payload;
        bytes[5] = (unsigned char)(dec >> 8);
        bytes[6] = (unsigned char)dec;
        layer->StampFrameChecksum(payload, size);
        ((unsigned char *)payload)[0] = 0x52;
        if (kind == DAT_00B58E20)
        {
            unk30 = 0;
        }
        layer->SendToEndpoint(endpointAddress, payload, size, 0, 0);
        StartAckTimer();
        if (kind == DAT_00B58E18)
        {
            StartSlotTimer(sequence % windowSize);
            return;
        }
        ::operator delete(payload);
    }
}

// FUNCTION: 0x00A41E60
int CNetLayerWindow::CanSendNow(unsigned int now)
{
    if (primaryQueue.ids.empty() && unk2C < windowSize && shrinkPending == 0)
    {
        return 1;
    }
    unsigned int window = sendDeadline;
    unsigned int count = frame1Length;
    if (count > 0x96)
    {
        unsigned int base = sendInterval;
        if (window >= (base >> 1))
        {
            window = window - (base >> 1);
        }
        if (count > 0x12c)
        {
            if (window >= (base >> 2))
            {
                window = window - (base >> 2);
            }
        }
    }
    if (sendTimerActive == 1 && now > window)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00A41ED0
int CNetLayerWindow::HasQueuedOutgoing()
{
    if (primaryQueue.ids.empty() && secondaryQueue.ids.empty())
        return 0;
    return 1;
}

// FUNCTION: 0x00A41F30
void CNetLayerWindow::SendQueuedFrame(unsigned short frameBufferId)
{
    unk2C = unk2C + 1;
    slotFrameIds[unk20 % windowSize] = frameBufferId;
    SendFrame((unsigned char)DAT_00B58E18, (unsigned short)unk20, frameBufferId);
    unk20 = unk20 + 1;
    if (unk20 > 0xffffu)
        unk20 = 0;
}

// FUNCTION: 0x00A41FE0
CNetLayerIdQueue::CNetLayerIdQueue(unsigned short tag)
{
    ids.defaultValue = tag;
}

// FUNCTION: 0x00A42010
unsigned short CNetLayerIdQueue::PopFront()
{
    if (!ids.empty())
    {
        unsigned short result = ids.std::list<unsigned short>::front();
        ids.pop_front();
        return result;
    }
    return ids.defaultValue;
}

// NONMATCHING: 42 bytes differ; VC8 /EHsc infers Reset (0x00A41B90) is nothrow in the same TU and omits mov byte ptr [esp+0x18], 3 (164 vs 169 bytes)
// FUNCTION: 0x00A42060
CNetLayerWindow::CNetLayerWindow() : primaryQueue(0), secondaryQueue(0), unk184(0), unk194(0)
{
    deflStream = 0;
    inflStream = 0;
    unk0 = 1;
    Reset(0);
}

// FUNCTION: 0x00A42110
void CNetLayerWindow::ReleaseAllFrames()
{
    while (unk184.ids.size() != 0)
    {
        unsigned short id = unk184.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (unk194.ids.size() != 0)
    {
        unsigned short id = unk194.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (primaryQueue.ids.size() != 0)
    {
        unsigned short id = primaryQueue.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (secondaryQueue.ids.size() != 0)
    {
        unsigned short id = secondaryQueue.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    for (unsigned int slot = 0; slot < 16; ++slot)
    {
        if (e124[slot] == 1)
        {
            layer->bufferPool->ChangeRefCount(d104[slot], -1, 1);
        }
        if (slotTimerActive[slot] == 1)
        {
            layer->bufferPool->ChangeRefCount(slotFrameIds[slot], -1, 1);
        }
    }
    if (deflStream != 0)
    {
        deflateEnd(deflStream);
        ::operator delete(deflStream);
        deflStream = 0;
    }
    if (inflStream != 0)
    {
        inflateEnd(inflStream);
        ::operator delete(inflStream);
        inflStream = 0;
    }
    Reset(layer);
}

// FUNCTION: 0x00A422B0
void CNetLayerWindow::SendPendingFrames()
{
    if (unk2C < windowSize && shrinkPending == 0)
    {
        if (unk20 % windowSize == 0 && secondaryQueue.ids.size() != 0)
        {
            unsigned short id = secondaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (primaryQueue.ids.size() != 0 && unk2C < windowSize && shrinkPending == 0)
        {
            unsigned short id = primaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (secondaryQueue.ids.size() != 0 && unk2C < windowSize && shrinkPending == 0)
        {
            unsigned short id = secondaryQueue.PopFront();
            SendQueuedFrame(id);
        }
    }
}

// FUNCTION: 0x00A42380
int CNetLayerWindow::Service(unsigned int code)
{
    unsigned int i = 0;
    unsigned int minDeadline = 0;
    unsigned int seq = 0;
    unsigned int chosenId = 0;
    unsigned int now = GetTickCount();
    unsigned int state = 0;
    if (windowSize > 0)
    {
        unsigned short *pa = slotFrameIds;
        unsigned int *pd = slotDeadlines;
        do
        {
            if (IsSlotTimerExpired(i, now) == 1 && (state == 0 || (state == 1 && minDeadline > *pd)))
            {
                state = 1;
                minDeadline = *pd;
                unsigned int id = *pa;
                chosenId = id;
                void *data;
                unsigned int sz;
                unsigned int aux;
                unsigned short nextId;
                layer->bufferPool->GetData(id, &data, &sz, &aux, &nextId, true);
                seq = (unsigned short)((unsigned short)((unsigned char *)data)[3] * 0x100 + ((unsigned char *)data)[4]);
            }
            ++i;
            ++pd;
            ++pa;
        } while (i < windowSize);
        if (state == 1)
        {
            resendCount = resendCount + 1;
            unk934 = 0;
            if (resendCount > 2 && windowSize > 1)
            {
                shrinkPending = 1;
            }
            SendFrame((unsigned char)DAT_00B58E18, (unsigned short)seq, (unsigned short)chosenId);
        }
    }
    if (CanSendNow(now) == 1)
    {
        FlushQueuedFrames();
    }
    if (IsAckTimerExpired(now) == 1)
    {
        SendFrame(DAT_00B58E1C, 0, 0);
    }
    if (!IsBeforeIdleDeadline(now))
    {
        if (code == (unsigned int)DAT_00B588C4)
        {
            layer->RemovePlayer(connectionId, -1, 1, 1);
        }
        if (code == (unsigned int)DAT_00B588C0)
        {
            layer->hostWindowIndex = DAT_00B58904;
            layer->ReturnToStartMenu(0x10532);
        }
        ReleaseAllFrames();
    }
    if (shrinkPending == 1)
    {
        ShrinkWindow();
    }
    if (unk934 >= 0x64 && windowSize < 0x10)
    {
        GrowWindow();
        unk934 = 0;
    }
    return 1;
}

// FUNCTION: 0x00A42570
int CNetLayerWindow::DeliverNextMessage(int channel)
{
    unsigned int endpointId;
    void *data;
    unsigned int dataSize;
    unsigned short index;
    unsigned short count;
    unsigned int id;
    unsigned short nextId;
    unsigned int length;
    void *block;

    {
        ReceiveCursor cursor;
        if (channel == 1 && !unk184.ids.empty())
            id = *unk184.ids.GetFirst(&cursor);
        else if (channel == 0 && !unk194.ids.empty())
            id = *unk194.ids.GetFirst(&cursor);
        else
            return 0;
    }
    if (static_cast<unsigned short>(id) == DAT_00B58EA8)
        return 0;

    data = 0;
    layer->bufferPool->GetData(id, &data, &dataSize, &endpointId, &nextId, true);
    if (data == 0)
        return 0;

    const unsigned char *header = static_cast<const unsigned char *>(data);
    count = (header[8] << 8) + header[9];
    if (count != 1)
    {
        // Every fragment must already be queued.
        ReceiveCursor cursor;
        if (channel == 1)
            unk184.ids.GetFirst(&cursor);
        else
            unk194.ids.GetFirst(&cursor);
        unsigned short available = 1;
        while (cursor.second && available < count)
        {
            if (channel == 1)
                unk184.ids.GetNext_0xC(&cursor);
            else
                unk194.ids.GetNext_0xC(&cursor);
            if (cursor.second)
                ++available;
        }
        if (count > available)
            return 0;
    }

    if (count == 1)
    {
        for (unsigned int remaining = dataSize; remaining > 0; remaining -= length)
        {
            block = static_cast<char *>(data) + (dataSize - remaining);
            const unsigned char *bytes = static_cast<const unsigned char *>(block);
            if (static_cast<const FrameHeader *>(block)->extendedLength)
                length = (((bytes[12] * 256 + bytes[13]) * 256 + bytes[10]) * 256) + bytes[11];
            else
                length = (bytes[10] << 8) + bytes[11];
            length += DAT_00B58E10;
            layer->DecodeAndDeliverFrame(connectionId, block, length);
        }
        if (channel == 1)
            id = unk184.PopFront();
        else
            id = unk194.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
        return 1;
    }

    block = ::operator new(count * DAT_00B58E08 + DAT_00B58E10);
    length = 0;
    for (index = 1; index <= count; ++index)
    {
        if (index == 1)
        {
            memcpy(block, data, dataSize);
            length += dataSize;
            if (channel == 1)
                id = unk184.PopFront();
            else
                id = unk194.PopFront();
            layer->bufferPool->ChangeRefCount(id, -1, 1);
        }
        else
        {
            // Pool IDs occupy the low word of the GetData argument.
            memcpy(&id, &DAT_00B58EA8, sizeof(DAT_00B58EA8));
            if (channel == 1)
            {
                if (unk184.ids.size() != 0)
                    id = unk184.PopFront();
            }
            else if (channel == 0 && unk194.ids.size() != 0)
            {
                id = unk194.PopFront();
            }
            data = 0;
            layer->bufferPool->GetData(id, &data, &dataSize, &endpointId, &nextId, true);
            data = static_cast<char *>(data) + DAT_00B58E10;
            dataSize -= DAT_00B58E10;
            memcpy(static_cast<char *>(block) + length, data, dataSize);
            length += dataSize;
            layer->bufferPool->ChangeRefCount(id, -1, 1);
        }
    }
    __assume(index > count);
    layer->DecodeAndDeliverFrame(connectionId, block, length);
    ::operator delete(block);
    return 1;
}

// The executable calls the queue destructor out of line.
#pragma inline_depth(0)

// FUNCTION: 0x00A428F0
CNetLayerWindow::~CNetLayerWindow()
{
    ReleaseAllFrames();
    unk0 = 0;
}

#pragma inline_depth()

// FUNCTION: 0x00A42A50
int CNetLayerWindow::QueueFramePrimary(unsigned short frameBufferId)
{
    if (primaryQueue.ids.size() == 0 && unk2C < windowSize && shrinkPending == 0)
    {
        SendQueuedFrame(frameBufferId);
        return 1;
    }
    primaryQueue.ids.push_back(frameBufferId);
    SendPendingFrames();
    return 1;
}

// FUNCTION: 0x00A42AB0
int CNetLayerWindow::QueueFrameSecondary(unsigned short frameBufferId)
{
    if (secondaryQueue.ids.size() == 0 && primaryQueue.ids.size() == 0 && unk2C < windowSize && shrinkPending == 0)
    {
        SendQueuedFrame(frameBufferId);
    }
    secondaryQueue.ids.push_back(frameBufferId);
    SendPendingFrames();
    return 1;
}

static __forceinline CNetLayerBufferPool *GetBufferPool(CNetLayer *layer)
{
    return layer->bufferPool;
}

static __forceinline bool IsNextFrameReady(const CNetLayerWindow &window)
{
    return window.e124[window.expectedRecvSeq % window.recvWindowSize] == 1;
}

static __forceinline unsigned short ReadSequence(const unsigned char (&bytes)[2])
{
    return static_cast<unsigned short>((bytes[0] << 8) + bytes[1]);
}

// FUNCTION: 0x00A42B10
int CNetLayerWindow::ReceiveFrame(void *frame, unsigned int size)
{
    StartIdleTimer();
    const FrameHeader *header = static_cast<const FrameHeader *>(frame);
    unsigned char frameType = header->type;
    unsigned int sequence = ReadSequence(header->sequence);
    unsigned int ack = ReadSequence(header->acknowledgement);
    unsigned int moreQueued = header->moreQueued;

    unsigned int dataType = DAT_00B58E18;
    if (frameType == dataType)
    {
        unsigned int expected = expectedRecvSeq;
        if (IsInWrappedRange(expected, sequence, unk28) == 1 && sequence != expected && unk30 == 1)
        {
            SendFrame(static_cast<unsigned char>(DAT_00B58E20), 0, 0);
        }
        if (IsInWrappedRange(expectedRecvSeq, sequence, unk28) == 1)
        {
            unsigned int *received = &e124[sequence % recvWindowSize];
            if (*received == 0)
            {
                *received = 1;
                unsigned short id = GetBufferPool(layer)->AllocateId(1);
                if (id == DAT_00B58EA8)
                {
                    return 0;
                }
                if (GetBufferPool(layer)->SetData(id, frame, size, 0, true, 0) == 1)
                {
                    GetBufferPool(layer)->ChangeRefCount(id, 1, 1);
                }
                d104[sequence % recvWindowSize] = id;
                if (moreQueued != 1 || e124[expectedRecvSeq % recvWindowSize] != 0)
                {
                    ackPending = 1;
                }
                while (IsNextFrameReady(*this))
                {
                    unsigned short queued = d104[expectedRecvSeq % recvWindowSize];
                    CNetLayerBufferPool *pool = GetBufferPool(layer);
                    const FrameHeader *ready = static_cast<const FrameHeader *>(pool->GetBuffer(queued, 1));
                    if (ready != 0 && (ready->messageFlags & 8) != 0)
                    {
                        unk184.ids.push_back(queued);
                    }
                    else
                    {
                        unk194.ids.push_back(queued);
                    }
                    hasIncomingFrames = 1;
                    unk30 = 1;
                    e124[expectedRecvSeq % recvWindowSize] = 0;
                    d104[expectedRecvSeq % recvWindowSize] = 0;
                    ++expectedRecvSeq;
                    if (static_cast<unsigned int>(expectedRecvSeq) > 0xffffU)
                    {
                        expectedRecvSeq = 0;
                    }
                    ++unk28;
                    if (static_cast<unsigned int>(unk28) > 0xffffU)
                    {
                        unk28 = 0;
                    }
                }
            }
        }
    }
    else if (frameType == DAT_00B58E20)
    {
        sequence = (ack + 1) & 0xffff;
        if (IsInWrappedRange(unk1C, sequence, unk20) != 0)
        {
            unsigned int frameId = slotFrameIds[sequence % windowSize];
            SendFrame(static_cast<unsigned char>(dataType), static_cast<unsigned short>(sequence),
                      static_cast<unsigned short>(frameId));
        }
    }

    unsigned long now = GetTickCount() + resendTimeout;
    unsigned int totalElapsed = 0;
    unsigned int count = 0;
    int inRange = IsInWrappedRange(unk1C, ack, unk20);
    while (inRange != 0)
    {
        unsigned int slot = unk1C % windowSize;
        ++unk934;
        --unk2C;
        resendCount = 0;
        ++count;
        unsigned int elapsed = now - slotDeadlines[slot];
        slotTimerActive[slot] = 0;
        slotDeadlines[slot] = 0;
        unsigned short releasedId = slotFrameIds[slot];
        const unsigned short &idRef = releasedId;
        totalElapsed += elapsed;
        GetBufferPool(layer)->ChangeRefCount(idRef, -1, 1);
        ++unk1C;
        if (unk1C > 0xffffU)
        {
            unk1C = 0;
        }
        inRange = IsInWrappedRange(unk1C, ack, unk20);
    }
    if (unk2C < windowSize && shrinkPending == 0)
    {
        SendPendingFrames();
    }
    if (totalElapsed > 0)
    {
        averagePingMs = (totalElapsed / count + averagePingMs * 9) / 10;
    }
    return 1;
}
