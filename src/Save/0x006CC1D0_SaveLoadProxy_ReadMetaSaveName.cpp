// Candidate for 0x006CC1D0 SaveLoadProxy::ReadMetaSaveName.
#include <intrin.h>
#include <stddef.h>
#include <xmmintrin.h>
// Supply the string operations omitted by this minimal dependency declaration.
#define throw() throw(); wstring(const wchar_t* text); wstring& operator=(const wstring& other)
#include "Gff4/StructReader.h"
#undef throw

// Model the returned string's lifetime around the explicit output buffer.
struct ReadText {
    int storage[sizeof(std::wstring) / sizeof(int)];
    __forceinline ReadText(Gff4::StructReader* reader, std::wstring& fallback, std::wstring*& result) {
        result = (std::wstring*)reader->ReadWStringById(storage, 0x41a8, &fallback);
    }
    __forceinline ~ReadText() { ((std::wstring*)storage)->~basic_string(); }
};
class SaveLoadProxy {
public:
    static void __stdcall ReadMetaSaveName(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);
};

// FUNCTION: 0x006CC1D0
void __stdcall SaveLoadProxy::ReadMetaSaveName(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)&s0;
    std::wstring defaultText(L"");
    std::wstring* result;
    *(std::wstring*)dest = (ReadText(reader, defaultText, result), *result);
}

