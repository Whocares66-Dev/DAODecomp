// Candidate for 0x00491460 LockerDownloadRequest::~LockerDownloadRequest.

namespace std {
class wstring {
public:
    ~wstring();
    wchar_t* ptr;
    unsigned size;
    unsigned res;
};
}

class LockerDownloadRequest {
public:
    ~LockerDownloadRequest();
    int pad0;
    std::wstring first;
    int pad1[4];
    std::wstring second;
};

// FUNCTION: 0x00491460
LockerDownloadRequest::~LockerDownloadRequest() {
}
