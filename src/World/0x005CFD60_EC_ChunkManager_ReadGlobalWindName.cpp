#include "Gff4/StructReader.h"

#define wstring native_wstring
#include <string>
#undef wstring

namespace std {
template<> __declspec(noinline) native_wstring::basic_string();
template<> __declspec(noinline) native_wstring::~basic_string();
template<> __declspec(noinline) native_wstring& native_wstring::operator=(const native_wstring&);
}

// ReadWStringById constructs the returned string in caller-provided storage.
struct ReadText {
    int storage[sizeof(std::wstring) / sizeof(int)];
    __forceinline ReadText(Gff4::StructReader* reader, const std::native_wstring& fallback, std::native_wstring*& result) {
        result = (std::native_wstring*)reader->ReadWStringById(storage, 0xbd3, (void*)&fallback);
    }
    __forceinline ~ReadText() { reinterpret_cast<std::wstring*>(storage)->~basic_string(); }
};
namespace EC {
class ChunkManager {
public:
    void ReadGlobalWindName(Gff4::StructReader* gff);
    char pad0[0x2c];
    std::wstring windName;
};
}
// FUNCTION: 0x005CFD60
void EC::ChunkManager::ReadGlobalWindName(Gff4::StructReader* gff)
{
    std::native_wstring* result;
    *(std::native_wstring*)&windName = (ReadText(gff, std::native_wstring(), result), *result);
}

