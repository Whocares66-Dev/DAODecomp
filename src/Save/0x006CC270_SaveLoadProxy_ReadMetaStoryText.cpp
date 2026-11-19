// Candidate for 0x006CC270 SaveLoadProxy::ReadMetaStoryText.

namespace std {
struct wstring {
    wstring();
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
    static void __stdcall ReadMetaStoryText(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);
};

// FUNCTION: 0x006CC270
void __stdcall SaveLoadProxy::ReadMetaStoryText(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)&s0;
    *(std::wstring*)dest = reader->ReadWStringById(0x407f, std::wstring());
}
