struct ZStream {
    int unk0;
    int pad4[7];
    int unk20;
    int unk24;
    int pad28[4];
};

void __cdecl Free(void* p);
int __cdecl deflateEnd(void* strm);
int __cdecl inflateEnd(void* strm);

class CNetLayerBufferPool {
public:
    unsigned int ChangeRefCount(unsigned short id, int delta, int noLock);
};

class CNetLayer {
public:
    int pad0[0x2950 / 4];
    CNetLayerBufferPool* bufferPool;
};

class CNetLayerIdQueue {
public:
    int unk0;
    int unk4;
    int size;
    int unkC;
    unsigned short PopFront();
};

class CNetLayerWindow {
public:
    int unk0;
    CNetLayer* layer;
    int pad8[(0x64 - 0x8) / 4];
    unsigned short a64[16];
    unsigned int b84[16];
    unsigned int bc4[16];
    unsigned short d104[16];
    unsigned int e124[16];
    CNetLayerIdQueue primaryQueue;
    CNetLayerIdQueue secondaryQueue;
    CNetLayerIdQueue unk184;
    CNetLayerIdQueue unk194;
    int pad1A4[(0x948 - 0x1A4) / 4];
    ZStream* deflStream;
    ZStream* inflStream;
    void Reset(void* netLayer);
    void ReleaseAllFrames();
};

// FUNCTION: 0x00A42110
void CNetLayerWindow::ReleaseAllFrames()
{
    while (unk184.size != 0) {
        unsigned short id = unk184.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (unk194.size != 0) {
        unsigned short id = unk194.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (primaryQueue.size != 0) {
        unsigned short id = primaryQueue.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (secondaryQueue.size != 0) {
        unsigned short id = secondaryQueue.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    unsigned short* puVar4 = a64;
    unsigned int* piVar2 = b84;
    int iVar3 = 0x10;
    do {
        if (piVar2[0x28] == 1) {
            layer->bufferPool->ChangeRefCount(puVar4[0x50], -1, 1);
        }
        if (*piVar2 == 1) {
            layer->bufferPool->ChangeRefCount(*puVar4, -1, 1);
        }
        piVar2 = piVar2 + 1;
        puVar4 = puVar4 + 1;
        iVar3 = iVar3 - 1;
    } while (iVar3 != 0);
    if (deflStream != 0) {
        deflateEnd(deflStream);
        Free(deflStream);
        deflStream = 0;
    }
    if (inflStream != 0) {
        inflateEnd(inflStream);
        Free(inflStream);
        inflStream = 0;
    }
    Reset(layer);
}
