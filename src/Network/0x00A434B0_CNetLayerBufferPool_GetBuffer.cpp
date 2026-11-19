class CNetLayerBufferPage {
public:
    void* GetBuffer(unsigned char slot);
};

class CNetLayerBufferPool {
public:
    void* GetBuffer(unsigned short id, int noLock);
    int Lock();
    int Unlock();
private:
    int pad0[6];
    CNetLayerBufferPage* pages[256];
};

// FUNCTION: 0x00A434B0
void* CNetLayerBufferPool::GetBuffer(unsigned short id, int noLock) {
    void* result;
    unsigned char hi = (unsigned char)(id >> 8);
    unsigned char lo = (unsigned char)id;
    if (noLock == 0) {
        Lock();
    }
    CNetLayerBufferPage* page = pages[hi];
    if (page != 0) {
        result = page->GetBuffer(lo);
    } else {
        result = 0;
    }
    if (noLock == 0) {
        Unlock();
    }
    return result;
}
