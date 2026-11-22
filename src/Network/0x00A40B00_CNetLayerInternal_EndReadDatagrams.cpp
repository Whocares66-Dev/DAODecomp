#include <windows.h>
#include "CNetLayerBufferPool.h"  // verified class header (tools/adopt.py)



extern WORD DAT_00B58EA8;

class CNetLayerInternal {
public:
    char pad0[0x86c];
    CNetLayerBufferPool* bufferPool;
    int reading;
    unsigned short readCurrentId;
    unsigned short readNextId;
    int EndReadDatagrams();
};

// FUNCTION: 0x00A40B00
int CNetLayerInternal::EndReadDatagrams()
{
    reading = 0;
    readCurrentId = DAT_00B58EA8;
    readNextId = DAT_00B58EA8;
    bufferPool->Unlock();
    return 1;
}
