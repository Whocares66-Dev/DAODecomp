namespace std {
class wstring {
public:
    ~wstring();
};
}

class CNetLayerSessionInfo {
public:
    ~CNetLayerSessionInfo();
private:
    int unk0;
    int unk4;
    std::wstring first;     // +0x08
    char pad0[0x34 - 0x08 - sizeof(std::wstring)];
    std::wstring second;    // +0x34
    char pad1[0x50 - 0x34 - sizeof(std::wstring)];
    std::wstring third;     // +0x50
    char pad2[0x78 - 0x50 - sizeof(std::wstring)];
};

// FUNCTION: 0x00A32CB0
CNetLayerSessionInfo::~CNetLayerSessionInfo()
{
}
