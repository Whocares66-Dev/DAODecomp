#include <windows.h>

class CNetLayerBufferPool {
public:
    void* GetData(unsigned short id, void** outData, unsigned int* outSize, unsigned int* outAux, unsigned short* outNextId, int locked);
    int Unlock();
};

class CNetLayerInternal {
public:
    int pad0[0x86c / 4];
    CNetLayerBufferPool* bufferPool;
    int reading;
    unsigned short readCurrentId;
    unsigned short readNextId;
    int ReadNextDatagram(void* outSender, void* outData, void* outSize);
};

// FUNCTION: 0x00A40A70
int CNetLayerInternal::ReadNextDatagram(void* outSender, void* outData, void* outSize)
{
    void* result = bufferPool->GetData(readCurrentId, (void**)outData, (unsigned int*)outSize,
                                       (unsigned int*)outSender, &readNextId, reading);
    if (result == (void*)1) {
        bufferPool->Unlock();
    }
    return (int)result;
}
