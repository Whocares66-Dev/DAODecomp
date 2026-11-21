#pragma once

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wchar_t* ptr;
    unsigned size;
    unsigned res;

};
}

class LockerDownloadRequest {
public:
    LockerDownloadRequest();
    LockerDownloadRequest(const LockerDownloadRequest& other);
    ~LockerDownloadRequest();
    int state;  // +0x0 own, 3 files; also: ? data (used, 2 files), ? d (used, 1 files)
    std::wstring first;  // +0x4 own, 4 files; also: ? first (used, 1 files)
    int pad1[4];
    std::wstring second;  // +0x20 own, 4 files; overlapped by weaker: ? second +0x2C
    int pad2[4];
    int unk3C;  // +0x3C own, 2 files
    int unk40;  // +0x40 own, 2 files
    bool flag44;  // +0x44 own, 3 files
};


