// Stand-in declarations for CNetLayerInternal::QueueReceivedDatagram (0x00A41480)

extern unsigned short DAT_00B58EA8;

class CNetLayerBufferPool {
public:
    int Lock();
    int Unlock();
    unsigned short AllocateId(int noLock);
    int SetData(unsigned short id, const void* data, unsigned int size, unsigned int aux, bool locked, int unused);
    unsigned int ChangeRefCount(unsigned short id, int delta, int noLock);
};

class CNetLayerInternal {
public:
    char pad0[0x86c];
    CNetLayerBufferPool* bufferPool;
    int TouchEndpoint(unsigned int endpointId);
    void QueueReceivedDatagram(void* data, int size, unsigned int endpointId);
};

// FUNCTION: 0x00A41480
void CNetLayerInternal::QueueReceivedDatagram(void* data, int size, unsigned int endpointId)
{
    bufferPool->Lock();
    TouchEndpoint(endpointId);
    unsigned short id = bufferPool->AllocateId(1);
    if (id != DAT_00B58EA8) {
        int r = bufferPool->SetData(id, data, size, endpointId, false, 1);
        if (r == 1) {
            bufferPool->ChangeRefCount(id, 1, 1);
        }
    }
    bufferPool->Unlock();
}
