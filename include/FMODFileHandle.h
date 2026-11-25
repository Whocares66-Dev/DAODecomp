#pragma once
// sizeof 0x14 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Multithreading/TaskQueue.h"
#include "Resources.h"
#include <stddef.h>

class FMODFileHandle {
public:
    FMODFileHandle();  // 0x005BE210
    ~FMODFileHandle();  // 0x005BE270

    int unk0;  // +0x0
    Resources unk4;  // +0x4
    int unk8;  // +0x8
    unsigned int size0C;  // +0xC
    Multithreading::Semaphore sem10;  // +0x10
};
typedef char FMODFileHandle_off_unk0[offsetof(FMODFileHandle, unk0) == 0x0 ? 1 : -1];
typedef char FMODFileHandle_off_unk4[offsetof(FMODFileHandle, unk4) == 0x4 ? 1 : -1];
typedef char FMODFileHandle_off_unk8[offsetof(FMODFileHandle, unk8) == 0x8 ? 1 : -1];
typedef char FMODFileHandle_off_size0C[offsetof(FMODFileHandle, size0C) == 0xC ? 1 : -1];
typedef char FMODFileHandle_off_sem10[offsetof(FMODFileHandle, sem10) == 0x10 ? 1 : -1];
typedef char FMODFileHandle_size[sizeof(FMODFileHandle) == 0x14 ? 1 : -1];
