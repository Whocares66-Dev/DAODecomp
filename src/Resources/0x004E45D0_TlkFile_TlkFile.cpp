// Candidate for 0x004E45D0 TlkFile::TlkFile.

namespace std {
struct wstring {
    wstring();
    ~wstring();
    void operator=(const wstring& other);
    wchar_t buf[8];
    unsigned size;
    unsigned res;
};
}

class TlkFile {
public:
    int unk0;
    int unk4;
    std::wstring fileName;
    TlkFile(std::wstring name, int extra);
};

// FUNCTION: 0x004E45D0
TlkFile::TlkFile(std::wstring name, int extra) : unk0(0), unk4(0)
{
    fileName = name;
}
