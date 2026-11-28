#include "CNetLayerWindow.h"
#include <windows.h>
#include "CNetLayer.h"
#include "CNetLayerBufferPool.h"
#include "ZStream.h"
#include <list>
#include <string.h>

extern int DAT_00B588F0;

int __cdecl deflateInit_(void *strm, int level, const char *version, int stream_size);

int __cdecl deflateReset(void *strm);

int __cdecl inflateInit_(void *strm, const char *version, int stream_size);

int __cdecl inflateReset(void *strm);

unsigned int FUN_0041E870();

extern int DAT_00B588B4;

extern int DAT_00B58DF4;
extern int DAT_00B588C0;
extern int DAT_00B588C4;
extern int DAT_00B58904;
extern unsigned int DAT_00B58E10;
extern unsigned int DAT_00B58E18;
extern unsigned char DAT_00B58E1C;
extern unsigned int DAT_00B58E20;

void __cdecl Free(void *p);

int __cdecl deflateEnd(void *strm);

int __cdecl inflateEnd(void *strm);

template <> void std::list<unsigned short>::push_back(const unsigned short &);

// FUNCTION: 0x00A417C0
void CNetLayerWindow::ResetCompressionStreams()
{
    if (deflStream == 0)
    {
        deflStream = (ZStream *)::operator new(0x38);
        deflStream->unk0 = 0;
        deflStream->unk20 = 0;
        deflStream->unk24 = 0;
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
        inflStream->unk0 = 0;
        inflStream->unk20 = 0;
        inflStream->unk24 = 0;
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
int __stdcall CNetLayerWindow::IsInWrappedRange(unsigned int lo, unsigned int x, unsigned int hi)
{
    if (((lo > x) || (x >= hi)) && ((hi >= lo) || (lo > x)) && ((x >= hi) || (hi >= lo)))
    {
        return 0;
    }
    return 1;
}

// FUNCTION: 0x00A41900
void CNetLayerWindow::StartIdleTimer()
{
    unk60 = 1;
    unsigned int now = FUN_0041E870();
    unk58 = now;
    unsigned __int64 sum = (unsigned __int64)(unsigned int)unk3C + (unsigned __int64)now;
    unsigned int hi = (unsigned int)(sum >> 32);
    unsigned int lo = (unsigned int)sum;
    if (hi != 0)
    {
        unk5C = 0xffffffffu;
    }
    else if (lo > 0xffffdfffu)
    {
        unk5C = 0xffffffffu;
    }
    else
    {
        unk5C = unk3C + now;
    }
}

// FUNCTION: 0x00A41950
int CNetLayerWindow::IsBeforeIdleDeadline(unsigned int now)
{
    if (unk60 == 0)
        return 1;
    return now < unk5C;
}

// FUNCTION: 0x00A41970
void CNetLayerWindow::StartAckTimer()
{
    unk48 = 1;
    unk44 = FUN_0041E870() + unk38;
    if (unk44 > 0xffffdfffu)
        unk44 = 0;
}

// FUNCTION: 0x00A419A0
int CNetLayerWindow::IsAckTimerExpired(unsigned int now)
{
    int r = 1;
    if (unk48 != 1 || now <= unk44)
        r = 0;
    return r;
}

// FUNCTION: 0x00A419C0
void CNetLayerWindow::StartSendTimer()
{
    unk54 = 1;
    DWORD t = FUN_0041E870();
    unk50 = t + unk40;
    if (unk50 > 0xffffdfffu)
        unk50 = 0;
}

// FUNCTION: 0x00A419F0
void CNetLayerWindow::StartSlotTimer(unsigned int slot)
{
    if (slot < unk92C)
    {
        b84[slot] = 1;
        bc4[slot] = FUN_0041E870() + unk34;
        if (bc4[slot] > 0xffffdfffu)
            bc4[slot] = 0;
    }
}

// FUNCTION: 0x00A41A40
int CNetLayerWindow::IsSlotTimerExpired(unsigned int slot, unsigned int now)
{
    if (slot < unk92C && b84[slot] == 1 && now > bc4[slot])
        return 1;
    return 0;
}

// FUNCTION: 0x00A41A70
void CNetLayerWindow::ShrinkWindow()
{
    unsigned int size = unk92C;
    if (size <= 4)
    {
        if (unk93C == 1)
        {
            unk93C = 0;
        }
        if (unk92C <= 4)
        {
            return;
        }
    }
    if (unk93C == 1)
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
                    unsigned int idx = i % unk92C;
                    if (idx >= (unk92C >> 1))
                    {
                        a64[idx - (unk92C >> 1)] = a64[idx];
                        b84[idx - (unk92C >> 1)] = b84[idx];
                        bc4[idx - (unk92C >> 1)] = bc4[idx];
                        a64[idx] = 0;
                        b84[idx] = 0;
                        bc4[idx] = 0;
                    }
                    i++;
                    if (i > 0xffff)
                    {
                        i = 0;
                    }
                } while (i != unk20);
            }
            unk92C = unk92C >> 1;
            unk93C = 0;
        }
    }
}

// FUNCTION: 0x00A41B70
void CNetLayerWindow::GrowWindow()
{
    if (unk92C < 0x10)
        unk92C = unk92C * 2;
}

// FUNCTION: 0x00A41B90
void CNetLayerWindow::Reset(void *netLayer)
{
    layer = (CNetLayer *)netLayer;
    unk8 = 0;
    unk18 = 100;
    unkC = DAT_00B588B4;
    unk10 = DAT_00B58DF4;
    unk14 = DAT_00B58DF4;
    unk20 = 0;
    unk28 = 0x10;
    unk1C = 0;
    unk2C = 0;
    unk24 = 0;
    unk30 = 1;
    unk34 = 0xdac;
    unk38 = 0x7d0;
    unk40 = 0x1f4;
    unk3C = 0xea60;
    unk940 = 0;
    unk944 = 0;
    for (int i = 0; i < 16; ++i)
    {
        a64[i] = 0;
        b84[i] = 0;
        bc4[i] = 0;
        d104[i] = 0;
        e124[i] = 0;
    }
    unk924 = 0;
    unk928 = 0;
    unk4C = 0;
    StartSendTimer();
    StartAckTimer();
    StartIdleTimer();
    unk934 = 0;
    unk938 = 0;
    unk93C = 0;
    unk92C = 0x10;
    unk930 = 0x10;
    unk0 = 1;
}

// FUNCTION: 0x00A41C90
int CNetLayerWindow::FlushQueuedFrames()
{
    layer->QueueFrame(unkC, 1, &frame1, unk928, 1);
    unsigned int flags = unk4C;
    unk928 = 0;
    if ((flags & 7) == 0)
    {
        layer->QueueFrame(unkC, 0, &frame0, unk924, 1);
        unk924 = 0;
    }
    unk4C = unk4C + 1;
    StartSendTimer();
    return 1;
}

// FUNCTION: 0x00A41D00
void CNetLayerWindow::SendFrame(unsigned char type, unsigned short sequence, void *payload)
{
    unsigned int size = 0;
    unsigned int aux;
    unsigned char t = type;
    unsigned int kind = t;
    if (kind == DAT_00B58E18)
    {
        layer->bufferPool->GetData((unsigned int)payload, &payload, &size, &aux, (unsigned short *)&type, true);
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
        unsigned short dec = (unsigned short)(unk24 - 1);
        bytes = (unsigned char *)payload;
        bytes[5] = (unsigned char)(dec >> 8);
        bytes[6] = (unsigned char)dec;
        layer->StampFrameChecksum(payload, size);
        ((unsigned char *)payload)[0] = 0x52;
        if (kind == DAT_00B58E20)
        {
            unk30 = 0;
        }
        layer->SendToEndpoint(unk14, payload, size, 0, 0);
        StartAckTimer();
        if (kind == DAT_00B58E18)
        {
            StartSlotTimer(sequence % unk92C);
            return;
        }
        ::operator delete(payload);
    }
}

// FUNCTION: 0x00A41E60
int CNetLayerWindow::CanSendNow(unsigned int now)
{
    if (primaryQueue.ids.empty() && unk2C < unk92C && unk93C == 0)
    {
        return 1;
    }
    unsigned int window = unk50;
    unsigned int count = unk928;
    if (count > 0x96)
    {
        unsigned int base = unk40;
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
    if (unk54 == 1 && now > window)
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
        if (b84[slot] == 1)
        {
            layer->bufferPool->ChangeRefCount(a64[slot], -1, 1);
        }
    }
    if (deflStream != 0)
    {
        deflateEnd(deflStream);
        Free(deflStream);
        deflStream = 0;
    }
    if (inflStream != 0)
    {
        inflateEnd(inflStream);
        Free(inflStream);
        inflStream = 0;
    }
    Reset(layer);
}

// FUNCTION: 0x00A422B0
void CNetLayerWindow::SendPendingFrames()
{
    if (unk2C < unk92C && unk93C == 0)
    {
        if (unk20 % unk92C == 0 && secondaryQueue.ids.size() != 0)
        {
            unsigned short id = secondaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (primaryQueue.ids.size() != 0 && unk2C < unk92C && unk93C == 0)
        {
            unsigned short id = primaryQueue.PopFront();
            SendQueuedFrame(id);
        }
        while (secondaryQueue.ids.size() != 0 && unk2C < unk92C && unk93C == 0)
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
    void *chosenId = 0;
    unsigned int now = FUN_0041E870();
    unsigned int state = 0;
    if (unk92C > 0)
    {
        unsigned short *pa = a64;
        unsigned int *pd = bc4;
        do
        {
            if (IsSlotTimerExpired(i, now) == 1 && (state == 0 || (state == 1 && minDeadline > *pd)))
            {
                state = 1;
                minDeadline = *pd;
                unsigned int id = *pa;
                chosenId = (void *)id;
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
        } while (i < unk92C);
        if (state == 1)
        {
            unk938 = unk938 + 1;
            unk934 = 0;
            if (unk938 > 2 && unk92C > 1)
            {
                unk93C = 1;
            }
            SendFrame((unsigned char)DAT_00B58E18, (unsigned short)seq, chosenId);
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
            layer->RemovePlayer(unkC, -1, 1, 1);
        }
        if (code == (unsigned int)DAT_00B588C0)
        {
            layer->hostWindowIndex = DAT_00B58904;
            layer->ReturnToStartMenu(0x10532);
        }
        ReleaseAllFrames();
    }
    if (unk93C == 1)
    {
        ShrinkWindow();
    }
    if (unk934 >= 0x64 && unk92C < 0x10)
    {
        GrowWindow();
        unk934 = 0;
    }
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
    if (primaryQueue.ids.size() == 0 && unk2C < unk92C && unk93C == 0)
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
    if (secondaryQueue.ids.size() == 0 && primaryQueue.ids.size() == 0 && unk2C < unk92C && unk93C == 0)
    {
        SendQueuedFrame(frameBufferId);
    }
    secondaryQueue.ids.push_back(frameBufferId);
    SendPendingFrames();
    return 1;
}
