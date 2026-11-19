namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wchar_t* ptr;
    unsigned size;
    unsigned res;
};
}

class LockerDownloadRequest {
public:
    LockerDownloadRequest();
    LockerDownloadRequest(const LockerDownloadRequest& other);
    ~LockerDownloadRequest();
    int state;
    std::wstring first;
    int pad1[4];
    std::wstring second;
    int pad2[4];
    int unk3C;
    int unk40;
    bool flag44;
};

// FUNCTION: 0x00491280
LockerDownloadRequest::LockerDownloadRequest(const LockerDownloadRequest& other)
    : state(other.state), first(other.first), second(other.second) {
    unk3C = other.unk3C;
    unk40 = other.unk40;
    flag44 = other.flag44;
}
