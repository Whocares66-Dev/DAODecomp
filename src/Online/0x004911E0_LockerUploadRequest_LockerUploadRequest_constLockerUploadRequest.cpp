// Candidate for 0x004911E0 LockerUploadRequest::LockerUploadRequest(const LockerUploadRequest&).

namespace std {
struct wstring {
    int pad0[7];
    wstring();
    wstring(const wstring& other);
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
    LockerUploadRequest(const LockerUploadRequest& other);
    LockerUploadRequest& operator=(const LockerUploadRequest& other);
};

// FUNCTION: 0x004911E0
LockerUploadRequest::LockerUploadRequest(const LockerUploadRequest& other)
    : unk0(other.unk0), unk4(other.unk4), name8(other.name8), name24(other.name24), name40(other.name40)
{
    unk5C = other.unk5C;
    unk60 = other.unk60;
    unk64 = other.unk64;
    unk65 = other.unk65;
    unk66 = other.unk66;
}
