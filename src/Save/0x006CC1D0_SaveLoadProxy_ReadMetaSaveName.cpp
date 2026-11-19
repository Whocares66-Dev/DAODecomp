// Candidate for 0x006CC1D0 SaveLoadProxy::ReadMetaSaveName.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace Gff4 {
class StructReader {
public:
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
};
}

class SaveLoadProxy {
public:
    static void __stdcall ReadMetaSaveName(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);
};

// FUNCTION: 0x006CC1D0
void __stdcall SaveLoadProxy::ReadMetaSaveName(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)&s0;
    std::wstring defaultText(L"");
    *(std::wstring*)dest = reader->ReadWStringById(0x41a8, defaultText);
}
