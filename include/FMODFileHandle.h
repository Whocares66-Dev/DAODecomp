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

    ECFileAccess::FileAccess *file;  // +0x0: FMODFileOpenCallback 0x005C1070,
                                     // FMODFileSeekCallback 0x005BE390
    Resources resource;              // +0x4
    unsigned int pos;                // +0x8: FMODFileSeekCallback 0x005BE390
    unsigned int size0C;             // +0xC
    Multithreading::Semaphore sem10; // +0x10
};
typedef char FMODFileHandle_off_file[offsetof(FMODFileHandle, file) == 0x0 ? 1 : -1];
typedef char FMODFileHandle_off_resource[offsetof(FMODFileHandle, resource) == 0x4 ? 1 : -1];
typedef char FMODFileHandle_off_pos[offsetof(FMODFileHandle, pos) == 0x8 ? 1 : -1];
typedef char FMODFileHandle_off_size0C[offsetof(FMODFileHandle, size0C) == 0xC ? 1 : -1];
typedef char FMODFileHandle_off_sem10[offsetof(FMODFileHandle, sem10) == 0x10 ? 1 : -1];
typedef char FMODFileHandle_size[sizeof(FMODFileHandle) == 0x14 ? 1 : -1];
