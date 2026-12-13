#pragma once
// sizeof 0x14 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Multithreading/TaskQueue.h"
#include "Resources.h"
#include <stddef.h>

namespace ECFileAccess
{
class FileAccess;
}

class FMODFileHandle
{
  public:
    FMODFileHandle();  // 0x005BE210
    ~FMODFileHandle(); // 0x005BE270

    ECFileAccess::FileAccess *file;        // +0x0: FMODFileOpenCallback 0x005C1070,
                                           // FMODFileSeekCallback 0x005BE390
    Resources resource;                    // +0x4
    unsigned int pos;                      // +0x8: FMODFileSeekCallback 0x005BE390
    unsigned int sizeBytes;                // +0xC
    Multithreading::Semaphore ioSemaphore; // +0x10
};
