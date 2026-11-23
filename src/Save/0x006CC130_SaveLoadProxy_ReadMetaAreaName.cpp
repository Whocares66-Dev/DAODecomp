#include <string>
namespace std {
template<> wstring::basic_string(const wchar_t*);
template<> wstring::~basic_string();
template<> wstring& wstring::operator=(const wstring&);
}
// Candidate for 0x006CC130 SaveLoadProxy::ReadMetaAreaName.

#include "Gff4/StringStorage.h"
#include "Gff4/StructReader.h"

// ABI adapter exposing string operations absent from the shared declaration.
typedef Gff4::StringStorage MetaString;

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
    *static_cast<std::wstring*>(dest) = (reader->*readString)(0x41a0, def).value();
}





