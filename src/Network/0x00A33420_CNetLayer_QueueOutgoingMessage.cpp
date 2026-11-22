// Candidate for 0x00A33420 CNetLayer::QueueOutgoingMessage. Check: python tools/daocheck.py <this file>
// Best state reached (15 daocheck runs): 671 bytes vs 676, 160 bytes differ. Remaining: the index and
// window pointer swap stack slots (+0x10/+0x14), and the split block is laid out out-of-line.

extern "C" void* __cdecl memset(void* dst, int value, unsigned int count);
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

extern unsigned int DAT_00B58E08;
extern unsigned int DAT_00B58E10;

class CNetLayerPlayerInfo {
public:
    int pad0[0x28 / 4];
    int unk28;
};

class CNetLayerWindow {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int pad10[0x194 / 4];
    unsigned char frame0[0x3c0];
    unsigned char frame1[0x3c0];
    unsigned int len0;
    unsigned int len1;
    int pad92C[0x24 / 4];

    void StartSendTimer();
};

class INetLayer {
public:
    virtual ~INetLayer();
    virtual int Initialize(void* owner) = 0;
    virtual void vf08() = 0;
    virtual int Shutdown() = 0;
    virtual int OpenUdpSockets(int kind, int arg2, int arg3, int port) = 0;
    virtual int CloseUdpSockets(int kind) = 0;
    virtual int StartSession(void* sessionName, unsigned int maxPlayers) = 0;
    virtual int HasPlayerPassword() = 0;
    virtual void* GetPlayerPassword() = 0;
    virtual int SetPlayerPassword(void* password) = 0;
    virtual void* GetGameMasterPassword() = 0;
    virtual int SetGameMasterPassword(void* password) = 0;
    virtual int EndSession() = 0;
    virtual int HasUsedConnection() = 0;
    virtual CNetLayerPlayerInfo* GetPlayerInfo(unsigned int index) = 0;
};

class CNetLayer : public INetLayer {
public:
    virtual ~CNetLayer();
    virtual int Initialize(void* owner);
    virtual void vf08();
    virtual int Shutdown();
    virtual int OpenUdpSockets(int kind, int arg2, int arg3, int port);
    virtual int CloseUdpSockets(int kind);
    virtual int StartSession(void* sessionName, unsigned int maxPlayers);
    virtual int HasPlayerPassword();
    virtual void* GetPlayerPassword();
    virtual int SetPlayerPassword(void* password);
    virtual void* GetGameMasterPassword();
    virtual int SetGameMasterPassword(void* password);
    virtual int EndSession();
    virtual int HasUsedConnection();
    virtual CNetLayerPlayerInfo* GetPlayerInfo(unsigned int index);

    int QueueFrame(int connection, int channel, void* frame, unsigned int length, int flags);
    int QueueOutgoingMessage(int target, void* data, unsigned int size, unsigned int flags);

    void* owner;
    void* internal;
    int initialized;
    CNetLayerWindow windows[4];
};

// FUNCTION: 0x00A33420
int CNetLayer::QueueOutgoingMessage(int target, void* data, unsigned int size, unsigned int flags)
{
    static unsigned int s_splitSize = 512;
    unsigned int i = 0;
    unsigned int* puVar6 = (unsigned int*)&windows[0].unk0C;
    do {
        unsigned int uVar7 = *puVar6;
        if (uVar7 == (unsigned int)target ||
            (uVar7 != 0xfffffffe &&
             ((puVar6[-1] == 1 && target == -1) ||
              (target == -9 && GetPlayerInfo(uVar7)->unk28 == 1))))
        {
            int channel;
            unsigned char* frame;
            unsigned int len;
            if ((flags & 4) != 0) {
                channel = 0;
                frame = (unsigned char*)(puVar6 + 0x66);
                len = puVar6[0x246];
            } else {
                channel = 1;
                frame = (unsigned char*)(puVar6 + 0x156);
                len = puVar6[0x247];
            }

            int flushed = 0;
            unsigned int flag2 = flags & 2;
            if (flag2 != 0 && len > 0) {
                QueueFrame(i, channel, frame, len, 1);
                len = 0;
                flushed = 1;
                memset(frame, 0, 0x3c0);
            }

            unsigned int remaining = size;
            unsigned int chunkCount = 0;
            while (remaining > 0 || chunkCount == 0) {
                if (DAT_00B58E10 + remaining + len > DAT_00B58E08) {
                    QueueFrame(i, channel, frame, len, 1);
                    len = 0;
                    flushed = 1;
                    memset(frame, 0, 0x3c0);
                }

                unsigned char* hdr = frame + len;
                len += DAT_00B58E10;
                memset(hdr, 0, DAT_00B58E10);

                if (chunkCount == 0) {
                    if ((flags & 0x10) != 0) {
                        hdr[7] |= 4;
                    }
                    if ((flags & 0x20) != 0) {
                        hdr[7] |= 1;
                    }
                    hdr[7] |= 2;
                    hdr[8] = 0;
                    hdr[9] = 1;
                    hdr[11] = (unsigned char)size;
                    if (size > 0xffff) {
                        hdr[7] |= 0x80;
                        hdr[10] = (unsigned char)(size >> 8);
                        hdr[12] = (unsigned char)(size >> 24);
                        hdr[13] = (unsigned char)(size >> 16);
                    } else {
                        hdr[7] &= 0x7f;
                        hdr[10] = (unsigned char)(size >> 8);
                        hdr[12] = 0;
                        hdr[13] = 0;
                    }
                }

                if (channel == 1) {
                    hdr[7] |= 8;
                }
                chunkCount += 1;

                unsigned int chunk = DAT_00B58E08 - len;
                if (chunk > remaining) {
                    chunk = remaining;
                }
                if (chunk > 0) {
                    memcpy(frame + len, (unsigned char*)data + (size - remaining), chunk);
                }
                len += chunk;
                remaining -= chunk;
            }

            if (flag2 != 0 || len >= s_splitSize) {
                QueueFrame(i, channel, frame, len, 1);
                len = 0;
                flushed = 1;
                memset(frame, 0, 0x3c0);
            }
            if (flushed == 1 || len == 0) {
                ((CNetLayerWindow*)((char*)puVar6 - 0xc))->StartSendTimer();
            }
            if (channel == 1) {
                puVar6[0x247] = len;
            } else {
                puVar6[0x246] = len;
            }

        }
        i++;
        puVar6 += 0x254;
    } while (i < 4);
    return 1;
}
