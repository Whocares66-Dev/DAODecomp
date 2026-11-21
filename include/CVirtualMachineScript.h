#pragma once

class CVirtualMachineStack;

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];  // 0x1C bytes

};
}

class CVirtualMachineStack {
public:
    void Clear();
};

class Resources {
public:
    int unk0;
    void* Data();
    int Size();
    Resources& operator=(const Resources& other);
    void Release();
    Resources();
    ~Resources();
};

class CVirtualMachineScript {
public:
    CVirtualMachineScript();
    bool ParseHeader(void* resource);
    void Clear();
    ~CVirtualMachineScript();
    CVirtualMachineStack* savedStack;  // +0x0 own, 2 files; also: ? savedStack (own, 3 files)
    int savedSp;  // +0x4 own, 5 files
    int startAddress;  // +0x8 own, 5 files
    int savedReturnDepth;  // +0xC own, 6 files
    int savedReturnAddresses[128];  // +0x10 own, 6 files
    int savedLevelBaseDepth;  // +0x210 own, 6 files
    int unk214;  // +0x214 own, 4 files; also: int field_0x214 (used, 1 files)
    unsigned char* code;  // +0x218 own, 5 files; also: void* code (used, 2 files), uint8_t* code (structs.csv, 1 files)
    int codeSize;  // +0x21C own, 7 files
    std::wstring name;  // +0x220 own, 7 files; also: int[7] namePad (own, 1 files)
    Resources resourceHandle;  // +0x23C own, 3 files; also: Resources resourceHandle (own, 1 files)
};


