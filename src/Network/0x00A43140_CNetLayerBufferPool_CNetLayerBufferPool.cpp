namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[8];
};
}

class CNetLayerBufferPage {
public:
    CNetLayerBufferPage();
    int pad0[0xC2];
};

void* operator new(unsigned int size);
void operator delete(void* p);

class CNetLayerBufferPool {
public:
    CNetLayerBufferPool();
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

// FUNCTION: 0x00A43140
CNetLayerBufferPool::CNetLayerBufferPool() : mutex(true, 0) {
    usedCount = 0;
    peakUsedCount = 0;
    firstUsedId = 0xffff;
    for (int i = 0; i < 0x100; ++i) {
        pages[i] = 0;
    }
    pageCount = 1;
    peakPageCount = 1;
    pages[0] = new CNetLayerBufferPage();
    currentPage = 0;
}
