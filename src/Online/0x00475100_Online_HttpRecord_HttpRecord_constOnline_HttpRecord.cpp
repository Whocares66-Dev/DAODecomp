namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Online {
class HttpRecord {
public:
    HttpRecord(const HttpRecord& other);
    bool unk00;
    int unk04;
    std::wstring name08;
    std::wstring name24;
    ~HttpRecord();
};
}

// FUNCTION: 0x00475100
Online::HttpRecord::HttpRecord(const Online::HttpRecord& other)
    : unk00(other.unk00), unk04(other.unk04), name08(other.name08), name24(other.name24) {}
