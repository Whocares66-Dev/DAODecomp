namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int unk[6];
};
}

namespace Online {
class EntitlementInfo {
public:
    EntitlementInfo();
    EntitlementInfo(const EntitlementInfo& src);
    std::wstring first;
    int unk18;
    int unk1C;
    int unk20;
    std::wstring second;
};
}

// FUNCTION: 0x00475170
Online::EntitlementInfo::EntitlementInfo(const EntitlementInfo& src)
    : first(src.first), unk1C(src.unk1C), unk20(src.unk20), second(src.second) {
}
