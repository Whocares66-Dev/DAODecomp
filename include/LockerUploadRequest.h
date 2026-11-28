#pragma once

#include "ECBase/ECString.h"

class LockerUploadRequest
{
  public:
    LockerUploadRequest();
    LockerUploadRequest(const LockerUploadRequest &other);
    LockerUploadRequest &operator=(const LockerUploadRequest &other);
    ~LockerUploadRequest();
    int unk0;                // +0x0 own, 9 files [type?]; also: int unk0 (used, 2 files),
                             // int[26] data (used, 1 files), ? d (used, 4 files)
    int unk4;                // +0x4 own, 6 files; also: int unk0, unk4 (used, 2 files), ? unk4
                             // (used, 3 files)
    ECBase::ECString name8;  // +0x8 own, 5 files; also: ECBase::ECString name8 (used, 1 files),
                             // std::wstring f08 (used, 1 files), ? name8 (used, 4 files)
    ECBase::ECString name24; // +0x24 own, 4 files; also: int[7] unk24 (used, 1
                             // files), ? name24 (used, 5 files)
    ECBase::ECString name40; // +0x40 own, 4 files; also: std::wstring name8, name24, name40
                             // (used, 4 files), std::wstring f40 (used, 1 files),
                             // ECBase::ECString name24, name40 (used, 1 files)
    int unk5C;               // +0x5C own, 4 files; also: int unk5c (used, 1 files), ? unk5C
                             // (used, 5 files)
    int unk60;               // +0x60 own, 5 files; also: int unk5C, unk60 (used, 5 files)
    unsigned char unk64;     // +0x64 own, 4 files; also: bool[4] flags (used, 1 files),
                             // unsigned char[4] flags (used, 1 files), ? unk64 (used, 4 files)
    unsigned char unk65;     // +0x65 own, 4 files; also: ? unk65 (used, 4 files)
    unsigned char unk66;     // +0x66 own, 4 files; also: unsigned char unk64, unk65,
                             // unk66 (used, 4 files)
};
