namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace Gff4 {
struct StructReader {
    unsigned int r[4];
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
};
}

class HeroInfo {
public:
    void ReadMetaName(Gff4::StructReader reader, std::wstring* dest);
};

// FUNCTION: 0x006CC090
void HeroInfo::ReadMetaName(Gff4::StructReader reader, std::wstring* dest)
{
    std::wstring defaultText(L"");
    *dest = reader.ReadWStringById(0x41a7, defaultText);
}
