// The legacy headers both declare std::wstring; isolate FileAccess's unused string type.
#define wstring FileAccessWString
#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
struct Semaphore {
    bool Wait(unsigned int timeoutMs);
    bool Release(long count);
};
}

struct FMODFileState {
    ECFileAccess::FileAccess* file;   // +0
    Resources res;                    // +4
    unsigned int pos;                 // +8
    unsigned int size;                // +0xc
    Multithreading::Semaphore sem;    // +0x10
};

extern "C" void* memcpy(void* dst, const void* src, unsigned int count);

// FUNCTION: 0x005BE2D0
int __stdcall FMODFileReadCallback(FMODFileState* s, void* buf, unsigned int count, unsigned int* read, int unused5)
{
    if (s == 0)
        return 0x25;
    if (read != 0) {
        s->sem.Wait(0xffffffff);
        unsigned int avail;
        if (s->pos < s->size)
            avail = s->size - s->pos;
        else
            avail = 0;
        if (s->file != 0) {
            unsigned int n = avail;
            if (count <= avail)
                n = count;
            *read = s->file->Read(buf, n, 1);
        } else {
            unsigned int n = count;
            if (count > avail)
                n = avail;
            *read = n;
            if (avail == 0) {
                s->sem.Release(1);
                return 0x16;
            }
            memcpy(buf, (char*)s->res.Data() + s->pos, n);
        }
        s->pos += *read;
        if (*read < count) {
            s->sem.Release(1);
            return 0x16;
        }
        s->sem.Release(1);
    }
    return 0;
}

