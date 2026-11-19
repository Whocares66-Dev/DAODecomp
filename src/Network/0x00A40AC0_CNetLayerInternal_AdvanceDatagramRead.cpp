#include <windows.h>

class CNetLayerBufferPool {
public:
    int Lock();
    unsigned int ChangeRefCount(unsigned short id, int delta, int noLock);
};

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
