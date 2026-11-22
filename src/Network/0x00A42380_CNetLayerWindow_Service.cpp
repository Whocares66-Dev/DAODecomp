#include <windows.h>

class CNetLayerWindow;
class CNetLayerBufferPool;

unsigned long __stdcall FUN_0041E870();

extern int DAT_00B588B4;
extern int DAT_00B58DF4;
extern int DAT_00B588C0;
extern int DAT_00B588C4;
extern int DAT_00B58904;
extern unsigned char DAT_00B58E18;
extern unsigned char DAT_00B58E1C;

#include <CNetLayer.h>

class CNetLayerBufferPool {
public:
    int GetData(unsigned int id, void** outData, unsigned int* outSize, unsigned int* outAux, unsigned short* outNextId, int locked);
};

class CNetLayerWindow {
public:
    int unk0;
    CNetLayer* layer;
    int unk8;
    int unkC;
    int pad10[(0x2c - 0x10) / 4];
    unsigned int unk2C;
    int pad30[(0x40 - 0x30) / 4];
    unsigned int unk40;
    unsigned int unk44;
    int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    int unk54;
    int pad58[(0x64 - 0x58) / 4];
    unsigned short a64[16];
    int slotFlag[16];
    unsigned int bc4[16];
    unsigned short d104[16];
    unsigned int e124[16];
    int pad164[(0x16c - 0x164) / 4];
    int unk16C;
    int pad170[(0x1a4 - 0x170) / 4];
    int unk1A4;
    int pad1A8[(0x564 - 0x1A8) / 4];
    int unk564;
    int pad568[(0x924 - 0x568) / 4];
    unsigned int unk924;
    unsigned int unk928;
    unsigned int unk92C;
    unsigned int unk930;
    unsigned int unk934;
    unsigned int unk938;
    unsigned int unk93C;
    unsigned int unk940;
    unsigned int unk944;
    int IsSlotTimerExpired(unsigned int slot, unsigned int now);
    int IsBeforeIdleDeadline(unsigned int now);
    int IsAckTimerExpired(unsigned int now);
    void ShrinkWindow();
    void GrowWindow();
    int FlushQueuedFrames();
    void SendFrame(unsigned char type, unsigned short sequence, void* payload);
    int CanSendNow(unsigned int now);
    void ReleaseAllFrames();
    void StartSendTimer();
    int Service(unsigned int code);
};

// callee body (matched elsewhere)
int CNetLayerWindow::IsSlotTimerExpired(unsigned int slot, unsigned int now)
{
    if (slot < unk92C && slotFlag[slot] == 1 && now > bc4[slot])
        return 1;
    return 0;
}

// callee body (matched elsewhere)
int CNetLayerWindow::IsAckTimerExpired(unsigned int now)
{
    int r = 1;
    if (unk48 != 1 || now <= unk44)
        r = 0;
    return r;
}

// callee body (matched elsewhere)
int CNetLayerWindow::CanSendNow(unsigned int now)
{
    if (unk16C == 0 && unk2C < unk92C && unk93C == 0) {
        return 1;
    }
    unsigned int window = unk50;
    unsigned int count = unk928;
    if (count > 0x96) {
        unsigned int base = unk40;
        if (window >= (base >> 1)) {
            window = window - (base >> 1);
        }
        if (count > 0x12c) {
            if (window >= (base >> 2)) {
                window = window - (base >> 2);
            }
        }
    }
    if (unk54 == 1 && now > window) {
        return 1;
    }
    return 0;
}

// callee body (matched elsewhere)
int CNetLayerWindow::FlushQueuedFrames()
{
    layer->QueueFrame(unkC, 1, &unk564, unk928, 1);
    unsigned int flags = unk4C;
    unk928 = 0;
    if ((flags & 7) == 0) {
        layer->QueueFrame(unkC, 0, &unk1A4, unk924, 1);
        unk924 = 0;
    }
    unk4C = unk4C + 1;
    StartSendTimer();
    return 1;
}

// FUNCTION: 0x00A42380
int CNetLayerWindow::Service(unsigned int code)
{
    unsigned int i = 0;
    unsigned int minDeadline = 0;
    unsigned int seq = 0;
    void* chosenId = 0;
    unsigned int now = FUN_0041E870();
    unsigned int state = 0;
    if (unk92C > 0) {
        unsigned short* pa = a64;
        unsigned int* pd = bc4;
        do {
            if (IsSlotTimerExpired(i, now) == 1 && (state == 0 || (state == 1 && minDeadline > *pd))) {
                state = 1;
                minDeadline = *pd;
                unsigned int id = *pa;
                chosenId = (void*)(unsigned int)id;
                void* data;
                unsigned int sz;
                unsigned int aux;
                unsigned short nextId;
                layer->bufferPool->GetData(id, &data, &sz, &aux, &nextId, true);
                seq = (unsigned short)((unsigned short)((unsigned char*)data)[3] * 0x100 + ((unsigned char*)data)[4]);
            }
            ++i;
            ++pd;
            ++pa;
        } while (i < unk92C);
        if (state == 1) {
            unk938 = unk938 + 1;
            unk934 = 0;
            if (unk938 > 2 && unk92C > 1) {
                unk93C = 1;
            }
            SendFrame(DAT_00B58E18, (unsigned short)seq, chosenId);
        }
    }
    if (CanSendNow(now) == 1) {
        FlushQueuedFrames();
    }
    if (IsAckTimerExpired(now) == 1) {
        SendFrame(DAT_00B58E1C, 0, 0);
    }
    if (!IsBeforeIdleDeadline(now)) {
        if (code == (unsigned int)DAT_00B588C4) {
            layer->RemovePlayer(unkC, -1, 1, 1);
        }
        if (code == (unsigned int)DAT_00B588C0) {
            layer->hostWindowIndex = DAT_00B58904;
            layer->ReturnToStartMenu(0x10532);
        }
        ReleaseAllFrames();
    }
    if (unk93C == 1) {
        ShrinkWindow();
    }
    if (unk934 >= 0x64 && unk92C < 0x10) {
        GrowWindow();
        unk934 = 0;
    }
    return 1;
}
