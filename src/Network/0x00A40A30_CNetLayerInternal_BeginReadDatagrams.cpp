#include <windows.h>

extern WORD DAT_00B58EA8;

class CNetLayerBufferPool {
public:
    int Lock();
    unsigned short GetFirstUsedId(int noLock);
};

class CNetLayerInternal {
public:
    char pad0[0x86c];
    CNetLayerBufferPool* bufferPool;
    int reading;
    unsigned short readCurrentId;
    unsigned short readNextId;
    int BeginReadDatagrams();
};

// FUNCTION: 0x00A40A30
int CNetLayerInternal::BeginReadDatagrams()
{
    reading = 1;
    bufferPool->Lock();
    readCurrentId = bufferPool->GetFirstUsedId(1);
    readNextId = DAT_00B58EA8;
    return 1;
}
