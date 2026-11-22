#include "../../include/LockerUploadRequest.h"

struct ECMemory {
    static void operator_delete(void* p) throw();
};

#include <stddef.h>
namespace {
typedef LockerUploadRequest StdLayoutClass0;
typedef char StdOffset0_unk0[offsetof(StdLayoutClass0, unk0) == 0x0 ? 1 : -1];
typedef char StdOffset0_unk4[offsetof(StdLayoutClass0, unk4) == 0x4 ? 1 : -1];
typedef char StdOffset0_name8[offsetof(StdLayoutClass0, name8) == 0x8 ? 1 : -1];
typedef char StdOffset0_name24[offsetof(StdLayoutClass0, name24) == 0x24 ? 1 : -1];
typedef char StdOffset0_name40[offsetof(StdLayoutClass0, name40) == 0x40 ? 1 : -1];
typedef char StdOffset0_unk5C[offsetof(StdLayoutClass0, unk5C) == 0x5C ? 1 : -1];
typedef char StdOffset0_unk60[offsetof(StdLayoutClass0, unk60) == 0x60 ? 1 : -1];
typedef char StdOffset0_unk64[offsetof(StdLayoutClass0, unk64) == 0x64 ? 1 : -1];
typedef char StdOffset0_unk65[offsetof(StdLayoutClass0, unk65) == 0x65 ? 1 : -1];
typedef char StdOffset0_unk66[offsetof(StdLayoutClass0, unk66) == 0x66 ? 1 : -1];
}

// From src/Online/0x004911E0_LockerUploadRequest_LockerUploadRequest_constLockerUploadRequest.cpp
// FUNCTION: 0x004911E0
LockerUploadRequest::LockerUploadRequest(const LockerUploadRequest& other)
    : unk0(other.unk0), unk4(other.unk4), name8(other.name8), name24(other.name24), name40(other.name40)
{
    unk5C = other.unk5C;
    unk60 = other.unk60;
    unk64 = other.unk64;
    unk65 = other.unk65;
    unk66 = other.unk66;
}

// From src/Online/0x00491300_LockerUploadRequest_LockerUploadRequest.cpp
// FUNCTION: 0x00491300
LockerUploadRequest::LockerUploadRequest()
{
    unk0 = 0;
    unk4 = 0;
    unk5C = -1;
    unk60 = 0;
    unk64 = 1;
    unk65 = 1;
    unk66 = 0;
}

// From src/Online/0x00491380_LockerUploadRequest_LockerUploadRequest.cpp
// FUNCTION: 0x00491380
LockerUploadRequest::~LockerUploadRequest()
{
    if (unk0 != 0) {
        ECMemory::operator_delete((void*)unk0);
        unk0 = 0;
    }
}

// From src/Online/0x00491900_LockerUploadRequest_operator.cpp
// FUNCTION: 0x00491900
LockerUploadRequest& LockerUploadRequest::operator=(const LockerUploadRequest& other)
{
    unk0 = other.unk0;
    unk4 = other.unk4;
    name8 = other.name8;
    name24 = other.name24;
    name40 = other.name40;
    unk5C = other.unk5C;
    unk60 = other.unk60;
    unk64 = other.unk64;
    unk65 = other.unk65;
    unk66 = other.unk66;
    return *this;
}
