namespace std {
struct wstring {
    int pad0[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class LockerUploadRequest {
public:
    int unk0;
    int unk4;
    std::wstring name8;
    std::wstring name24;
    std::wstring name40;
    int unk5C;
    int unk60;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    LockerUploadRequest();
    LockerUploadRequest& operator=(const LockerUploadRequest& other);
};

// FUNCTION: 0x00491300
LockerUploadRequest::LockerUploadRequest()
{
    unk0 = 0;
    unk4 = 0;
    unk5C = -1;
    unk60 = 0;
    unk64 = 1;
    unk65 = 1;
    unk66 = 0;
}
