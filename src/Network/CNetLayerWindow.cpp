// The original translation unit of CNetLayerWindow + CNetLayerIdQueue (0x00A417C0..0x00A42E60).
// FLAGS: /O2 /Ob1 /Oy /GS /EHs /Gy /GF /MT /GR

#include "PCH/CorePCH.h"
#include "CNetLayerWindow.h"
#include <windows.h>
#include "CNetLayer.h"
#include "CNetLayerBufferPool.h"
#include <zlib.h>
#include <list>
#include <string.h>
#include "CNetLayerIdQueue.h"

extern "C" unsigned long __stdcall GetTickCount(); // called through the import thunk 0x0041E870, not dllimport

extern const int DAT_00B588F0;

extern const int DAT_00B588B4;

extern const unsigned int DAT_00B58DF4;
extern const int DAT_00B588C0;
extern const int DAT_00B588C4;
extern const int DAT_00B58904;
extern const unsigned short DAT_00B58EA8;
extern const unsigned int DAT_00B58E08;
extern const unsigned int DAT_00B58E10;
extern const unsigned int DAT_00B58E18;
extern const unsigned int DAT_00B58E1C;
extern const unsigned int DAT_00B58E20;

typedef ECBase::ECList<unsigned short>::Cursor ReceiveCursor;
template __declspec(noinline) __declspec(nothrow) ReceiveCursor::pair();
// FUNCTION: 0x00A42A10 std::list<unsigned short>::push_back
template __declspec(noinline) void std::list<unsigned short>::push_back(const unsigned short &);

// FUNCTION: 0x00A417C0
void CNetLayerWindow::ResetCompressionStreams()
{
    if (deflStream == 0)
    {
        deflStream = new z_stream;
        deflStream->next_in = 0;
        deflStream->zalloc = 0;
        deflStream->zfree = 0;
        if (deflateInit(deflStream, DAT_00B588F0) != 0)
        {
            delete deflStream;
            deflStream = 0;
        }
    }
    else
    {
        if (deflateReset(deflStream) != 0)
        {
            delete deflStream;
            deflStream = 0;
        }
    }

    if (inflStream == 0)
    {
        inflStream = new z_stream;
        inflStream->next_in = 0;
        inflStream->zalloc = 0;
        inflStream->zfree = 0;
        if (inflateInit(inflStream) != 0)
        {
            delete inflStream;
            inflStream = 0;
        }
    }
    else
    {
        if (inflateReset(inflStream) != 0)
        {
            delete inflStream;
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
    const unsigned int timeout = idleTimeout;
    const unsigned __int64 start = now;
    if (start + timeout > 0xffffdfffu)
    {
        idleDeadline = 0xffffffffu;
    }
    else
    {
        idleDeadline = timeout + now;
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
        unsigned int start = sendBase;
        unsigned int cur = start;
        unsigned int count = 0;
        while (cur != nextSendSeq)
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
            unsigned int i = sendBase;
            if (i != nextSendSeq)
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
                } while (i != nextSendSeq);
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
void CNetLayerWindow::Reset(CNetLayer *netLayer)
{
    layer = netLayer;
    inUse = 0;
    averagePingMs = 100;
    connectionId = DAT_00B588B4;
    endpointId = DAT_00B58DF4;
    endpointAddress = DAT_00B58DF4;
    nextSendSeq = 0;
    recvWindowEnd = 0x10;
    sendBase = 0;
    framesInFlight = 0;
    expectedRecvSeq = 0;
    nakAllowed = 1;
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
        recvFrameIds[i] = 0;
        recvSlotFilled[i] = 0;
    }
    frame0Length = 0;
    frame1Length = 0;
    flushCount = 0;
    StartSendTimer();
    StartAckTimer();
    StartIdleTimer();
    acksSinceResend = 0;
    resendCount = 0;
    shrinkPending = 0;
    windowSize = 0x10;
    recvWindowSize = 0x10;
    initialized = 1;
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
    unsigned int kind = type;
    if (kind == DAT_00B58E18)
    {
        unsigned short nextId;
        layer->bufferPool->GetData(frameBufferId, &payload, &size, &aux, &nextId, true);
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
        GetFrameHeader(payload)->moreQueued = !primaryQueue.ids.empty();
        GetFrameHeader(payload)->type = type;
        FrameHeader *outgoing = GetFrameHeader(payload);
        outgoing->sequence[0] = sequence >> 8;
        outgoing->sequence[1] = sequence & 0xff;
        const unsigned short lastReceived = expectedRecvSeq - 1;
        FrameHeader *ack = GetFrameHeader(payload);
        ack->acknowledgement[0] = lastReceived >> 8;
        ack->acknowledgement[1] = lastReceived & 0xff;
        layer->StampFrameChecksum(payload, size);
        GetFrameHeader(payload)->marker = 'R';
        if (kind == DAT_00B58E20)
        {
            nakAllowed = 0;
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
    if (primaryQueue.ids.empty() && framesInFlight < windowSize && shrinkPending == 0)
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
    framesInFlight = framesInFlight + 1;
    slotFrameIds[nextSendSeq % windowSize] = frameBufferId;
    SendFrame(DAT_00B58E18, nextSendSeq, frameBufferId);
    nextSendSeq = nextSendSeq + 1;
    if (nextSendSeq > 0xffffu)
        nextSendSeq = 0;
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

// FUNCTION: 0x00A42060
CNetLayerWindow::CNetLayerWindow() : primaryQueue(0), secondaryQueue(0), receivedChannel1(0), receivedChannel0(0)
{
    deflStream = 0;
    inflStream = 0;
    initialized = 1;
    Reset(0);
}

// FUNCTION: 0x00A42110
void CNetLayerWindow::ReleaseAllFrames()
{
    while (receivedChannel1.ids.size() != 0)
    {
        unsigned short id = receivedChannel1.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (receivedChannel0.ids.size() != 0)
    {
        unsigned short id = receivedChannel0.PopFront();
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
        if (recvSlotFilled[slot] == 1)
        {
            layer->bufferPool->ChangeRefCount(recvFrameIds[slot], -1, 1);
        }
        if (slotTimerActive[slot] == 1)
        {
            layer->bufferPool->ChangeRefCount(slotFrameIds[slot], -1, 1);
        }
    }
    if (deflStream != 0)
    {
        deflateEnd(deflStream);
        delete deflStream;
        deflStream = 0;
    }
    if (inflStream != 0)
    {
        inflateEnd(inflStream);
        delete inflStream;
        inflStream = 0;
    }
    Reset(layer);
}

// FUNCTION: 0x00A422B0
void CNetLayerWindow::SendPendingFrames()
{
    if (framesInFlight < windowSize && shrinkPending == 0)
    {
        if (nextSendSeq % windowSize == 0 && secondaryQueue.ids.size() != 0)
        {
            unsigned short id = secondaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (primaryQueue.ids.size() != 0 && framesInFlight < windowSize && shrinkPending == 0)
        {
            unsigned short id = primaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (secondaryQueue.ids.size() != 0 && framesInFlight < windowSize && shrinkPending == 0)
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
    unsigned short seq = 0;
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
                seq = ReadNetworkWord(GetFrameHeader(data)->sequence);
            }
            ++i;
            ++pd;
            ++pa;
        } while (i < windowSize);
        if (state == 1)
        {
            resendCount = resendCount + 1;
            acksSinceResend = 0;
            if (resendCount > 2 && windowSize > 1)
            {
                shrinkPending = 1;
            }
            SendFrame(DAT_00B58E18, seq, chosenId);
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
        if (code == DAT_00B588C4)
        {
            layer->RemovePlayer(connectionId, -1, 1, 1);
        }
        if (code == DAT_00B588C0)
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
    if (acksSinceResend >= 0x64 && windowSize < 0x10)
    {
        GrowWindow();
        acksSinceResend = 0;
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
    unsigned short id;
    unsigned short nextId;
    unsigned int length;

    {
        ReceiveCursor cursor;
        if (channel == 1 && !receivedChannel1.ids.empty())
            id = *receivedChannel1.ids.GetFirst(&cursor);
        else if (channel == 0 && !receivedChannel0.ids.empty())
            id = *receivedChannel0.ids.GetFirst(&cursor);
        else
            return 0;
    }
    if (id == DAT_00B58EA8)
        return 0;

    data = 0;
    layer->bufferPool->GetData(id, &data, &dataSize, &endpointId, &nextId, true);
    if (data == 0)
        return 0;

    const unsigned short count = ReadNetworkWord(GetFrameHeader(data)->fragmentCount);
    if (count != 1)
    {
        // Every fragment must already be queued.
        ReceiveCursor cursor;
        if (channel == 1)
            receivedChannel1.ids.GetFirst(&cursor);
        else
            receivedChannel0.ids.GetFirst(&cursor);
        unsigned short available = 1;
        while (cursor.second && available < count)
        {
            if (channel == 1)
                receivedChannel1.ids.GetNext_0xC(&cursor);
            else
                receivedChannel0.ids.GetNext_0xC(&cursor);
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
            unsigned char *block = static_cast<unsigned char *>(data) + (dataSize - remaining);
            const FrameHeader *part = GetFrameHeader(block);
            if (part->extendedLength)
            {
                const unsigned char *high = block + sizeof(FrameHeader);
                length = (high[0] << 8) + high[1];
                length = (length << 8) + part->payloadLength[0];
                length = (length << 8) + part->payloadLength[1];
            }
            else
                length = (part->payloadLength[0] << 8) + part->payloadLength[1];
            length += DAT_00B58E10;
            layer->DecodeAndDeliverFrame(connectionId, block, length);
        }
        if (channel == 1)
            id = receivedChannel1.PopFront();
        else
            id = receivedChannel0.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
        return 1;
    }

    void *block = ::operator new(count * DAT_00B58E08 + DAT_00B58E10);
    length = 0;
    for (index = 1; index <= count; ++index)
    {
        if (index == 1)
        {
            memcpy(block, data, dataSize);
            length += dataSize;
            if (channel == 1)
                id = receivedChannel1.PopFront();
            else
                id = receivedChannel0.PopFront();
            layer->bufferPool->ChangeRefCount(id, -1, 1);
        }
        else
        {
            id = DAT_00B58EA8;
            if (channel == 1)
            {
                if (receivedChannel1.ids.size() != 0)
                    id = receivedChannel1.PopFront();
            }
            else if (channel == 0 && receivedChannel0.ids.size() != 0)
            {
                id = receivedChannel0.PopFront();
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

// FUNCTION: 0x00A428F0
CNetLayerWindow::~CNetLayerWindow()
{
    ReleaseAllFrames();
    initialized = 0;
}

// FUNCTION: 0x00A42A50
int CNetLayerWindow::QueueFramePrimary(unsigned short frameBufferId)
{
    if (primaryQueue.ids.size() == 0 && framesInFlight < windowSize && shrinkPending == 0)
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
    if (secondaryQueue.ids.size() == 0 && primaryQueue.ids.size() == 0 && framesInFlight < windowSize &&
        shrinkPending == 0)
    {
        SendQueuedFrame(frameBufferId);
    }
    secondaryQueue.ids.push_back(frameBufferId);
    SendPendingFrames();
    return 1;
}

static inline CNetLayerBufferPool *GetBufferPool(CNetLayer *layer)
{
    return layer->bufferPool;
}

// FUNCTION: 0x00A42B10
int CNetLayerWindow::ReceiveFrame(void *frame, unsigned int size)
{
    StartIdleTimer();
    const FrameHeader *header = GetFrameHeader(frame);
    unsigned char frameType = header->type;
    unsigned int sequence = ReadNetworkWord(header->sequence);
    unsigned int ack = ReadNetworkWord(header->acknowledgement);
    unsigned int moreQueued = header->moreQueued;

    unsigned int dataType = DAT_00B58E18;
    if (frameType == dataType)
    {
        unsigned int expected = expectedRecvSeq;
        if (IsInWrappedRange(expected, sequence, recvWindowEnd) == 1 && sequence != expected && nakAllowed == 1)
        {
            SendFrame(DAT_00B58E20, 0, 0);
        }
        if (IsInWrappedRange(expectedRecvSeq, sequence, recvWindowEnd) == 1)
        {
            unsigned int *received = &recvSlotFilled[sequence % recvWindowSize];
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
                recvFrameIds[sequence % recvWindowSize] = id;
                if (moreQueued != 1 || recvSlotFilled[expectedRecvSeq % recvWindowSize] != 0)
                {
                    ackPending = 1;
                }
                while (recvSlotFilled[expectedRecvSeq % recvWindowSize] == 1)
                {
                    unsigned short queued = recvFrameIds[expectedRecvSeq % recvWindowSize];
                    CNetLayerBufferPool *pool = GetBufferPool(layer);
                    const FrameHeader *ready = GetFrameHeader(pool->GetBuffer(queued, 1));
                    if (ready != 0 && (ready->messageFlags & 8) != 0)
                    {
                        receivedChannel1.ids.push_back(queued);
                    }
                    else
                    {
                        receivedChannel0.ids.push_back(queued);
                    }
                    hasIncomingFrames = 1;
                    nakAllowed = 1;
                    recvSlotFilled[expectedRecvSeq % recvWindowSize] = 0;
                    recvFrameIds[expectedRecvSeq % recvWindowSize] = 0;
                    ++expectedRecvSeq;
                    if (expectedRecvSeq > 0xffffU)
                    {
                        expectedRecvSeq = 0;
                    }
                    ++recvWindowEnd;
                    if (recvWindowEnd > 0xffffU)
                    {
                        recvWindowEnd = 0;
                    }
                }
            }
        }
    }
    else if (frameType == DAT_00B58E20)
    {
        sequence = (ack + 1) & 0xffff;
        if (IsInWrappedRange(sendBase, sequence, nextSendSeq) != 0)
        {
            unsigned short frameId = slotFrameIds[sequence % windowSize];
            SendFrame(dataType, sequence, frameId);
        }
    }

    unsigned long now = GetTickCount() + resendTimeout;
    unsigned int totalElapsed = 0;
    unsigned int count = 0;
    int inRange = IsInWrappedRange(sendBase, ack, nextSendSeq);
    while (inRange != 0)
    {
        unsigned int slot = sendBase % windowSize;
        ++acksSinceResend;
        --framesInFlight;
        resendCount = 0;
        ++count;
        unsigned int elapsed = now - slotDeadlines[slot];
        slotTimerActive[slot] = 0;
        slotDeadlines[slot] = 0;
        unsigned short releasedId = slotFrameIds[slot];
        const unsigned short &idRef = releasedId;
        totalElapsed += elapsed;
        GetBufferPool(layer)->ChangeRefCount(idRef, -1, 1);
        ++sendBase;
        if (sendBase > 0xffffU)
        {
            sendBase = 0;
        }
        inRange = IsInWrappedRange(sendBase, ack, nextSendSeq);
    }
    if (framesInFlight < windowSize && shrinkPending == 0)
    {
        SendPendingFrames();
    }
    if (totalElapsed > 0)
    {
        averagePingMs = (totalElapsed / count + averagePingMs * 9) / 10;
    }
    return 1;
}
