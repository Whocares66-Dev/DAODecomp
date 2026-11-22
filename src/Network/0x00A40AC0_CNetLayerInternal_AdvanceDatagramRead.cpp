#include <windows.h>
#include "CNetLayerBufferPool.h"  // verified class header (tools/adopt.py)



class CNetLayerInternal {
public:
    char pad0[0x86c];
    CNetLayerBufferPool* bufferPool;
    int reading;
    unsigned short readCurrentId;
    unsigned short readNextId;
    int AdvanceDatagramRead();
};

// FUNCTION: 0x00A40AC0
int CNetLayerInternal::AdvanceDatagramRead()
{
    bufferPool->Lock();
    bufferPool->ChangeRefCount(readCurrentId, -1, reading);
    readCurrentId = readNextId;
    return 1;
}
