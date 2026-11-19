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
    std::wstring first;     // +0x08
    int unk24;
    int unk28;
    int unk2C;
    unsigned char unk30;
    char unk31;
    char pad0[0x34 - 0x32];
    std::wstring second;    // +0x34
    std::wstring third;     // +0x50
    short unk6C;
    int unk70;
    int unk74;
};

// FUNCTION: 0x00A32D20
CNetLayerSessionInfo* CNetLayerSessionInfo::AssignFromListEntry(void* entry)
{
    unk0 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk0;
    unk4 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk4;
    unk5 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk5;
    unk6 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk6;
    unk7 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk7;
    first = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->first;
    unk24 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk24;
    unk28 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk28;
    unk2C = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk2C;
    unk30 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk30;
    second = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->second;
    third = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->third;
    unk6C = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk6C;
    unk70 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk70;
    unk74 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk74;
    unk31 = ((CNetLayerSessionInfo*)(*(char**)((char*)entry + 0x5c)))->unk31;
    return this;
}
