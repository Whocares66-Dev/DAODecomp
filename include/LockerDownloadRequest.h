#pragma once

#include "ECBase/ECString.h"

// 0x48 bytes. The two strings are ECStrings: the constructors and destructor build, copy and free them through
// ECString's own out-of-line members (0x004C0D90, 0x004C2510 and the destructor).
class LockerDownloadRequest {
public:
    LockerDownloadRequest();
    LockerDownloadRequest(const LockerDownloadRequest& other);
    ~LockerDownloadRequest();
    int state;                  // +0x00
    ECBase::ECString first;     // +0x04
    ECBase::ECString second;    // +0x20
    int unk3C;                  // +0x3C
    int unk40;                  // +0x40
    bool flag44;                // +0x44
};
