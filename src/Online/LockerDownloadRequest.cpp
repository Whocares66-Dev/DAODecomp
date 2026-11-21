#include "../../include/LockerDownloadRequest.h"

// From src/Online/0x00491280_LockerDownloadRequest_LockerDownloadRequest_constLockerDownloadRequest.cpp
// FUNCTION: 0x00491280
LockerDownloadRequest::LockerDownloadRequest(const LockerDownloadRequest& other)
    : state(other.state), first(other.first), second(other.second) {
    unk3C = other.unk3C;
    unk40 = other.unk40;
    flag44 = other.flag44;
}

// From src/Online/0x00491400_LockerDownloadRequest_LockerDownloadRequest.cpp
// FUNCTION: 0x00491400
LockerDownloadRequest::LockerDownloadRequest() {
    state = -1;
    flag44 = true;
}

// From src/Online/0x00491460_LockerDownloadRequest_LockerDownloadRequest.cpp
// FUNCTION: 0x00491460
LockerDownloadRequest::~LockerDownloadRequest() {
}
