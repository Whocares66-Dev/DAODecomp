// Candidate for 0x00477F10 OnlineFeatures::SetCurrentAccountName. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    void operator=(const wstring& other);
private:
    int unk[7];
};
}

class OnlineFeatures {
public:
    void SetCurrentAccountName(const std::wstring& name);
private:
    int pad0[0x1AFA];           // 0x00..0x6BE8
    std::wstring accountName;   // 0x6BE8
    std::wstring accountName2;  // 0x6C04
};

// FUNCTION: 0x00477F10
void OnlineFeatures::SetCurrentAccountName(const std::wstring& name)
{
    accountName = name;
    if (*(int*)((char*)&name + 0x14) != 0) {
        accountName2 = name;
    }
}
