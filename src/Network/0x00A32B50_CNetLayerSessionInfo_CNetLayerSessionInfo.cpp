namespace std {
class wstring {
public:
    wstring();
    ~wstring();
private:
    int _data[7];
};
}

class CNetLayerSessionInfo {
public:
    CNetLayerSessionInfo();
    ~CNetLayerSessionInfo();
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
    char unk30;
    char pad0[0x34 - 0x31];
    std::wstring second;    // +0x34
    std::wstring third;     // +0x50
    short unk6C;
    char pad1[0x78 - 0x6E];
};

// FUNCTION: 0x00A32B50
CNetLayerSessionInfo::CNetLayerSessionInfo()
{
    unk4 = (unsigned char)255;
    unk5 = (unsigned char)255;
    unk0 = 0;
    unk6 = 0;
    unk7 = 0;
    unk24 = 1;
    unk28 = 0;
    unk2C = 0;
    unk30 = 1;
    unk6C = 0;
}
