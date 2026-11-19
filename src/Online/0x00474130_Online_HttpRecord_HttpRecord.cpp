namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Online {
class HttpRecord {
public:
    HttpRecord();
    bool unk00;
    int unk04;
    std::wstring name08;
    std::wstring name24;
    ~HttpRecord();
};
}

// FUNCTION: 0x00474130
Online::HttpRecord::HttpRecord() : unk00(false), unk04(0) {}
