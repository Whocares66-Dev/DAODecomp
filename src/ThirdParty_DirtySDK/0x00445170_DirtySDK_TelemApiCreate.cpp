#include <string.h>
namespace FESL { void* Alloc(unsigned size, int tag, int group); }
namespace DirtySDK {
int DirtyMemGroupQuery();

struct TelemApi {
    char pad0[4];
    int memGroup;
    char pad1[0x4b8 - 8];
    char* buf0;
    int size0;
    char* buf1;
    int size1;
    char pad2[0x668 - 0x4c8];
    int userData;
    int ringSize;
    char pad3[0x678 - 0x670];
    int unk678;
    int threshold;
    int timeout;
    char* ring;
};

// FUNCTION: 0x00445170
TelemApi* TelemApiCreate(int ringSize, int userData) {
    const int n = 0x400;
    int memGroup =DirtyMemGroupQuery();
    if (ringSize == 0) ringSize = 0x40;
    unsigned size = ringSize * 0x1c + 0xe88;
    TelemApi* t = (TelemApi*)FESL::Alloc(size, 0x74656c6d, memGroup);
    if (t) {
        memset(t, 0, size);
        char* p = (char*)t + 0x688;
        t->buf0 = p;
        p += n;
        t->buf1 = p;
        p += n;
        p += 0;
        t->ring = p;
        t->ringSize = ringSize;
        unsigned th = (unsigned)(ringSize * 0x4b) / 100;
        t->userData = userData;
        t->memGroup = memGroup;
        t->size0 = n;
        t->size1 = n;
        t->unk678 = 5;
        t->timeout = 15000;
        t->threshold = th;
    }
    return t;
}
}
