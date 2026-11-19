namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk[6];
};
}

namespace Online {
class EntitlementInfo {
public:
    EntitlementInfo();
    std::wstring first;
    int pad18[(0x24 - 0x18) / 4];
    std::wstring second;
};
}

// FUNCTION: 0x00474190
Online::EntitlementInfo::EntitlementInfo() {
}
