#pragma once
#include <stddef.h>

// DirtySDK locker file metadata (0x18C bytes, LockerManager::GetDirectoryEntry
// 0x004923A0 & StartUpload 0x004945C0).
class DirectoryEntry
{
  public:
    char fileName[0x80];
    char description[0x80];
    char gameName[0x40];
    char fileType[0x10];
    char identifier[0x14];
    char metadata[0x14];
    int attributes;
    int fileSize;
    int localSize;
    int permissions;
    int version;
};

typedef char DirectoryEntry_size[sizeof(DirectoryEntry) == 0x18C ? 1 : -1];
