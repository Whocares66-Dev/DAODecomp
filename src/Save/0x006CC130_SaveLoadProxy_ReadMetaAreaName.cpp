// Candidate for 0x006CC130 SaveLoadProxy::ReadMetaAreaName.

#include "Gff4/StructReader.h"

// ABI adapter exposing string operations absent from the shared declaration.
namespace std {
template<class Character> struct basic_string : wstring {
    basic_string(const Character* text);
    ~basic_string();
    basic_string& operator=(const basic_string& other);
};
}
typedef std::basic_string<wchar_t> MetaString;

class SaveLoadProxy {
public:
    static void __stdcall ReadMetaAreaName(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);
};

// FUNCTION: 0x006CC130
void __stdcall SaveLoadProxy::ReadMetaAreaName(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)&s0;
    MetaString def(L"");
    typedef MetaString (Gff4::StructReader::*ReadStringMethod)(unsigned int, MetaString&);
    ReadStringMethod readString = reinterpret_cast<ReadStringMethod>(&Gff4::StructReader::ReadWStringById);
    *(MetaString*)dest = (reader->*readString)(0x41a0, def);
}





