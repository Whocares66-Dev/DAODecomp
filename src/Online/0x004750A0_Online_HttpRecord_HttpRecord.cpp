// Candidate for 0x004750A0 Online::HttpRecord::~HttpRecord.

namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
}

namespace Online {
class HttpRecord {
public:
    int pad0[2];
    std::wstring name08;
    std::wstring name24;
    ~HttpRecord();
};
}

// FUNCTION: 0x004750A0
Online::HttpRecord::~HttpRecord() {}
