#include <string>
namespace std {
template<> wstring::~basic_string();
template<> wstring& wstring::operator=(const wstring&);
}
// Candidate for 0x006CC270 SaveLoadProxy::ReadMetaStoryText.

#include "Gff4/StructReader.h"




// The default string constructor receives its output storage in ECX.
std::wstring __fastcall FUN_004c0d90();

// ReadWStringById constructs a string in caller-provided return storage.
struct StoryText {
    int storage[sizeof(std::wstring) / sizeof(int)];
    __forceinline StoryText(Gff4::StructReader* reader, const std::wstring& fallback, std::wstring*& result) {
        result = (std::wstring*)reader->ReadWStringById(storage, 0x407f, (void*)&fallback);
    }
    __forceinline ~StoryText() { reinterpret_cast<std::wstring*>(storage)->~basic_string(); }
    __forceinline const std::wstring& value() const {
        return *reinterpret_cast<const std::wstring*>(storage);
    }
};

class SaveLoadProxy {
public:
    static void __stdcall ReadMetaStoryText(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);
};

// FUNCTION: 0x006CC270
void __stdcall SaveLoadProxy::ReadMetaStoryText(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)&s0;
    std::wstring* result;
    *(std::wstring*)dest = (StoryText(reader, FUN_004c0d90(), result), *result);
}

