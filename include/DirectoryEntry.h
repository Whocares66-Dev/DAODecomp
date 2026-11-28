#pragma once
#include <stddef.h>

// DirtySDK locker file metadata (0x18C bytes, LockerManager::GetDirectoryEntry
// 0x004923A0 & StartUpload 0x004945C0).
class DirectoryEntry
{
  public:
    char unk0[0x80];
    char unk80[0x80];
    char unk100[0x40];
    char unk140[0x10];
    char unk150[0x14];
    char unk164[0x14];
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
};

typedef char DirectoryEntry_size[sizeof(DirectoryEntry) == 0x18C ? 1 : -1];
