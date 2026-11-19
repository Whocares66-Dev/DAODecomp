namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

class CNetLayerPlayerInfo {
public:
    int inUse;
    std::wstring name4;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    std::wstring str30;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    std::wstring str60;
    std::wstring str7c;
    std::wstring str98;
    unsigned char unkB4;
    int unkB8;
    std::wstring strBC;
    std::wstring strD8;
    int unkF4;
    int unkF8;
    unsigned short unkFC;
    CNetLayerPlayerInfo();
    void Clear();
};

// FUNCTION: 0x00A41710
CNetLayerPlayerInfo::CNetLayerPlayerInfo()
{
    this->Clear();
}
