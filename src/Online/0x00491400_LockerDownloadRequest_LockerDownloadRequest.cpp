// Candidate for 0x00491400 LockerDownloadRequest::LockerDownloadRequest.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t* ptr;
    unsigned size;
    unsigned res;
};
}

class LockerDownloadRequest {
public:
    LockerDownloadRequest();
    ~LockerDownloadRequest();
    int state;
    std::wstring first;
    int pad1[4];
    std::wstring second;
    int pad2[6];
    bool flag44;
};

// FUNCTION: 0x00491400
LockerDownloadRequest::LockerDownloadRequest() {
    state = -1;
    flag44 = true;
}
