#include "Gff4/StructReader.h"

// String operations absent from the reader header use the native string ABI.
namespace std {
template<class C> struct char_traits;
template<class C> class allocator;
template<class C, class T = char_traits<C>, class A = allocator<C> > class basic_string {
public:
    int storage[7];
    basic_string(const C*);
    ~basic_string();
    basic_string& operator=(const basic_string&);
};
typedef basic_string<wchar_t> native_wstring;
}
typedef char CheckStringSize[(sizeof(std::native_wstring) == sizeof(std::wstring)) ? 1 : -1];

// A string return slot has the same ABI as the reader's explicit output buffer.
// The typed return preserves temporary lifetime and the returned buffer address.
typedef std::native_wstring (Gff4::StructReader::*ReadMetaString)(unsigned int, void*);
class HeroInfo {
public:
    void ReadMetaName(Gff4::StructReader reader, std::wstring* dest);
};

// FUNCTION: 0x006CC090
void HeroInfo::ReadMetaName(Gff4::StructReader reader, std::wstring* dest)
{
    std::native_wstring defaultText(L"");
    *reinterpret_cast<std::native_wstring*>(dest) = (reader.*reinterpret_cast<ReadMetaString>(&Gff4::StructReader::ReadWStringById))(0x41a7, &defaultText);
}
