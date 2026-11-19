namespace std {
struct wstring {
    int pad0[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

struct ECMemory {
    static void operator_delete(void* p) throw();
};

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
    ~LockerUploadRequest();
    LockerUploadRequest& operator=(const LockerUploadRequest& other);
};

// FUNCTION: 0x00491380
LockerUploadRequest::~LockerUploadRequest()
{
    if (unk0 != 0) {
        ECMemory::operator_delete((void*)unk0);
        unk0 = 0;
    }
}
