// Candidate for 0x004B1C80 OnlineFeatures::GetSku. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& source);
};
}

class OnlineFeatures {
public:
    std::wstring* GetSku(std::wstring* out);
private:
    int pad0[0x6c74 / 4];   // 0x0000..0x6C74
    std::wstring sku;       // 0x6C74
};

// FUNCTION: 0x004B1C80
std::wstring* OnlineFeatures::GetSku(std::wstring* out)
{
    volatile int tmp = 0;   // the original's 4-byte local slot at [esp+8]
    out->std::wstring::wstring(sku);
    return out;
}
