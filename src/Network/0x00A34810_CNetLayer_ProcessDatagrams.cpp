// Candidate for 0x00A34810 CNetLayer::ProcessDatagrams. Check: python tools/daocheck.py <this file>

#include <INetLayer.h>

class CClientExoApp;
extern unsigned char DAT_00B58E1C;

class CNetLayerInternal {
public:
    int BeginReadDatagrams();
    int ReadNextDatagram(unsigned int* sender, void** data, unsigned int* size);
    int AdvanceDatagramRead();
    int EndReadDatagrams();
};

class CNetLayerWindow {
public:
    int pad0[2];
    int unk8;
    int unkC;
    int endpointId;
    char pad1[0x940 - 0x14];
    int unk940;
    int unk944;
    char pad2[0x950 - 0x948];
    int DeliverNextMessage(int channel);
    void SendFrame(unsigned char type, unsigned short sequence, void* payload);
    int ReceiveFrame(void* frame, unsigned int size);
};

class CNetLayer : public INetLayer {
public:
    CClientExoApp* owner;
    CNetLayerInternal* internal;
    int initialized;
    CNetLayerWindow windows[4];
    char pad2550[0x42954 - 0x2550];
    unsigned int crcTable[256];
    char pad42D54[0x4323C - 0x42D54];
    unsigned int ComputeCrc32(void* data, unsigned int length);
    unsigned int highestWindowIndex;

    int FindConnectionByEndpoint(int endpointId, int* outIndex);
    int VerifyFrameChecksum(void* packet, unsigned int length);
    int DeliverUnconnectedDatagram(unsigned int endpointId, void* data, unsigned int size);
    int ProcessDatagrams(unsigned int flush);
};

int CNetLayer::FindConnectionByEndpoint(int endpointId, int* outIndex)
{
    unsigned int i = 0;
    while (!(windows[i].unk8 == 1 && windows[i].endpointId == endpointId)) {
        if (++i >= 4)
            return 0;
    }
    *outIndex = i;
    return 1;
}

unsigned int CNetLayer::ComputeCrc32(void* data, unsigned int length)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    if (!(length <= 0)) {
        const unsigned char* p = (const unsigned char*)data;
        do {
            unsigned int t = crcTable[(p[i] ^ crc) & 0xff];
            ++i;
            crc = (crc >> 8) ^ t;
        } while (i < length);
    }
    return crc;
}

extern unsigned int DAT_00B58E10;
extern unsigned int DAT_00B58E14;

int CNetLayer::VerifyFrameChecksum(void* packet, unsigned int length)
{
    if (length < DAT_00B58E10)
        return 0;
    unsigned int crc = ComputeCrc32((char*)packet + DAT_00B58E14, length - DAT_00B58E14);
    unsigned char* bytes = static_cast<unsigned char*>(packet);
    unsigned short stored = (unsigned short)(bytes[1] * 0x100 + bytes[2]);
    return stored == (unsigned short)crc && bytes[0] == 'R';
}

#pragma warning(disable: 4716)
// FUNCTION: 0x00A34810
int CNetLayer::ProcessDatagrams(unsigned int flush)
{
    unsigned int size = 0;
    void* data;
    unsigned int sender;
    int connIndex;
    if (initialized != 0) {
        int r;
        internal->BeginReadDatagrams();
        r = internal->ReadNextDatagram(&sender, &data, &size);
        while (r == 1) {
            int found = FindConnectionByEndpoint(sender, &connIndex);
            if (found == 1 && VerifyFrameChecksum(data, size) == 1) {
                windows[connIndex].ReceiveFrame(data, size);
            } else {
                DeliverUnconnectedDatagram(sender, data, size);
            }
            internal->AdvanceDatagramRead();
            r = internal->ReadNextDatagram(&sender, &data, &size);
        }
        internal->EndReadDatagrams();
        unsigned int i = 0;
        do {
            if (windows[i].unk8 == 1) {
                if (flush == 1 && windows[i].unk940 == 1) {
                    while (windows[i].DeliverNextMessage(1) == 1) {}
                    while (windows[i].DeliverNextMessage(0) == 1) {}
                    windows[i].unk940 = 0;
                }
                if (windows[i].unk944 == 1) {
                    windows[i].SendFrame(DAT_00B58E1C, 0, 0);
                    windows[i].unk944 = 0;
                }
            }
            ++i;
        } while (i <= highestWindowIndex);
    }
}
