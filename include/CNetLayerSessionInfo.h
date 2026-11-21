#pragma once

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
private:
    int _data[7];
};
}

class CNetLayerSessionInfo {
public:
    CNetLayerSessionInfo();
    ~CNetLayerSessionInfo();
    CNetLayerSessionInfo* AssignFromListEntry(void* entry);
private:
    int unk0;
    unsigned char unk4;
    unsigned char unk5;
    char unk6;
    char unk7;
    std::wstring first;
    int unk24;
    int unk28;
    int unk2C;
    unsigned char unk30;
    char unk31;
    char pad0[0x34 - 0x32];
    std::wstring second;
    std::wstring third;
    short unk6C;
    int unk70;
    int unk74;
};
