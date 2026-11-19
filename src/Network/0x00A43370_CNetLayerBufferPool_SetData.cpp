namespace Multithreading {
class Mutex {
public:
    Mutex(bool a, int b);
    bool Lock(int timeout);
    bool Unlock();
};
}

class CNetLayerBufferPage {
public:
    int SetData(unsigned char slot, const void* data, unsigned int size, unsigned int aux, int unused);
};

class CNetLayerBufferPool {
public:
    int Lock();
    int Unlock();
    int SetData(unsigned short id, const void* data, unsigned int size, unsigned int aux, int locked, int unused);
private:
    unsigned short firstUsedId;
    unsigned short unk2;
    unsigned int currentPage;
    unsigned int usedCount;
    unsigned int peakUsedCount;
    unsigned int pageCount;
    unsigned int peakPageCount;
    CNetLayerBufferPage* pages[256];
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x00A43370
int CNetLayerBufferPool::SetData(unsigned short id, const void* data, unsigned int size, unsigned int aux, int locked, int unused) {
    if (unused == 0) {
        Lock();
    }
    if (pages[(unsigned char)(id >> 8)] != 0) {
        int r = pages[(unsigned char)(id >> 8)]->SetData((unsigned char)id, data, size, aux, locked);
        if (unused == 0) {
            Unlock();
        }
        return r;
    }
    if (unused == 0) {
        Unlock();
    }
    return 0;
}
