#ifndef WIN32
#define WIN32
#endif
#include <fmod.hpp>

#include "ECFileAccess/FileAccess.h"  // verified class header (tools/adopt.py)
extern unsigned char DAT_00AF0460;

namespace Multithreading {
class Semaphore {
public:
    bool Wait(unsigned int timeoutMs);
    bool Release(long count);
};
}

namespace ECFileAccess {

}

struct FMODFile {
    ECFileAccess::FileAccess* file;
    int unk4;
    int pos;
    int size;
    Multithreading::Semaphore semaphore;
};

// FUNCTION: 0x005BE390
FMOD_RESULT F_CALLBACK FMODFileSeekCallback(void* handle, unsigned int pos, void* userdata)
{
    FMODFile* h = (FMODFile*)handle;
    if (h == 0) {
        return FMOD_ERR_INVALID_PARAM;
    }
    h->semaphore.Wait(0xffffffff);
    if (h->file != 0) {
        unsigned long r = h->file->Seek(DAT_00AF0460, pos, 0);
        if (r >= (unsigned long)h->size) {
            h->semaphore.Release(1);
            return FMOD_ERR_FILE_EOF;
        }
    } else {
        if (pos >= (unsigned int)h->size) {
            h->semaphore.Release(1);
            return FMOD_ERR_FILE_EOF;
        }
    }
    h->pos = pos;
    h->semaphore.Release(1);
    return FMOD_OK;
}
