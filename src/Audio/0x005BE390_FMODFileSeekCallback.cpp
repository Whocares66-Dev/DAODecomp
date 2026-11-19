// Candidate for 0x005BE390 FMODFileSeekCallback.

extern unsigned char DAT_00AF0460;

namespace Multithreading {
class Semaphore {
public:
    bool Wait(unsigned int timeoutMs);
    bool Release(long count);
};
}

namespace ECFileAccess {
class FileAccess {
public:
    unsigned long Seek(unsigned char origin, long distance, long distanceHigh);
};
}

struct FMODFile {
    ECFileAccess::FileAccess* file;
    int unk4;
    int pos;
    int size;
    Multithreading::Semaphore semaphore;
};

// FUNCTION: 0x005BE390
int __stdcall FMODFileSeekCallback(FMODFile* h, unsigned int pos, void* unused)
{
    if (h == 0) {
        return 0x25;
    }
    h->semaphore.Wait(0xffffffff);
    if (h->file != 0) {
        unsigned long r = h->file->Seek(DAT_00AF0460, pos, 0);
        if (r >= (unsigned long)h->size) {
            h->semaphore.Release(1);
            return 0x16;
        }
    } else {
        if (pos >= (unsigned int)h->size) {
            h->semaphore.Release(1);
            return 0x16;
        }
    }
    h->pos = pos;
    h->semaphore.Release(1);
    return 0;
}
