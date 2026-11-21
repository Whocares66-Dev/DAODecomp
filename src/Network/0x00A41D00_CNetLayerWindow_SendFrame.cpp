struct Header { char pad[7]; unsigned char low:4; unsigned char type:2; unsigned char flag:1; unsigned char high:1; };
class CNetLayerBufferPool {
public:
    void* GetData(unsigned short id, void** outData, unsigned int* outSize, unsigned int* outAux, unsigned short* outNextId, bool locked);
};

extern int DAT_00B58E10;
extern int DAT_00B58E18;
extern int DAT_00B58E20;
void* operator_new(unsigned int size);
void operator_delete(void* p);
void* memset(void* dst, int value, unsigned int count);

class CNetLayer {
public:
    int pad0[0x2950 / 4];
    CNetLayerBufferPool* bufferPool;
    void StampFrameChecksum(void* packet, unsigned int length);
    int SendToEndpoint(int endpointId, void* data, unsigned int length, int kind, int port);
};

class CNetLayerWindow {
public:
    int pad0;
    CNetLayer* layer;
    int pad8[(0x10 - 0x8) / 4];
    int unk10;
    int unk14;
    int pad18[(0x24 - 0x18) / 4];
    unsigned short unk24;
    unsigned short pad26;
    int unk28;
    int unk2C;
    int unk30;
    int pad34[(0x16c - 0x34) / 4];
    int unk16C;
    int pad170[(0x92c - 0x170) / 4];
    unsigned int unk92C;
    void StartAckTimer();
    void StartSlotTimer(unsigned int slot);
    void SendFrame(unsigned char type, unsigned short sequence, void* payload);
};

// FUNCTION: 0x00A41D00
void CNetLayerWindow::SendFrame(unsigned char type, unsigned short sequence, void* payload)
{
    unsigned int size = 0;
    unsigned int aux;
    unsigned char t = type;
    unsigned int kind = t;
    if (kind == DAT_00B58E18) {
        layer->bufferPool->GetData((unsigned short)(unsigned int)payload, &payload, &size, &aux, (unsigned short*)&type, true);
    } else {
        payload = operator_new(DAT_00B58E10);
        if (payload == 0) {
            return;
        }
        size = DAT_00B58E10;
        memset(payload, 0, size);
    }
    if (payload != 0 && size > 0) {

        ((unsigned char*)payload)[7] = ((unsigned char*)payload)[7] ^ ((((unk16C != 0) << 6) ^ ((unsigned char*)payload)[7]) & 0x40);
        ((Header*)payload)->type = t;
        unsigned char* bytes = (unsigned char*)payload;
        bytes[3] = (unsigned char)(sequence >> 8);
        bytes[4] = (unsigned char)sequence;
        unsigned short dec = (unsigned short)(unk24 - 1);
        bytes = (unsigned char*)payload;
        bytes[5] = (unsigned char)(dec >> 8);
        bytes[6] = (unsigned char)dec;
        layer->StampFrameChecksum(payload, size);
        ((unsigned char*)payload)[0] = 0x52;
        if (kind == DAT_00B58E20) {
            unk30 = 0;
        }
        layer->SendToEndpoint(unk14, payload, size, 0, 0);
        StartAckTimer();
        if (kind == DAT_00B58E18) {
            StartSlotTimer(sequence % unk92C);
            return;
        }
        operator_delete(payload);
    }
}





