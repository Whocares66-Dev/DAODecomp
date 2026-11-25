#include "CNetLayerIdQueue.h"  // verified class header (tools/adopt.py)
#include "CNetLayerBufferPool.h"  // verified class header (tools/adopt.py)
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



#include <CNetLayer.h>



#include "CNetLayerWindow.h"


// FUNCTION: 0x00A42110
void CNetLayerWindow::ReleaseAllFrames()
{
    while (unk184.ids.size() != 0) {
        unsigned short id = unk184.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (unk194.ids.size() != 0) {
        unsigned short id = unk194.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (primaryQueue.ids.size() != 0) {
        unsigned short id = primaryQueue.PopFront();
        layer->bufferPool->ChangeRefCount(id, -1, 1);
    }
    while (secondaryQueue.ids.size() != 0) {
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
