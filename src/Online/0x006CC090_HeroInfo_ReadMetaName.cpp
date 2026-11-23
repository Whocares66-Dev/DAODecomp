#include <string>
namespace std {
template<> wstring::basic_string(const wchar_t*);
template<> wstring::~basic_string();
template<> wstring& wstring::operator=(const wstring&);
}
#include "Gff4/StringStorage.h"
#include "Gff4/StructReader.h"

// String operations absent from the reader header use the native string ABI.

// A string return slot has the same ABI as the reader's explicit output buffer.
// The typed return preserves temporary lifetime and the returned buffer address.
typedef Gff4::StringStorage (Gff4::StructReader::*ReadMetaString)(unsigned int, void*);
class HeroInfo {
public:
    void ReadMetaName(Gff4::StructReader reader, std::wstring* dest);
};

// FUNCTION: 0x006CC090
void HeroInfo::ReadMetaName(Gff4::StructReader reader, std::wstring* dest)
{
    Gff4::StringStorage defaultText(L"");
    *dest = (reader.*reinterpret_cast<ReadMetaString>(&Gff4::StructReader::ReadWStringById))(0x41a7, &defaultText).value();
}
