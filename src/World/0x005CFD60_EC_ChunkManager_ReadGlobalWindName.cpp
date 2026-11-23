#include <string>
namespace std {
template<> wstring::basic_string();
template<> wstring::~basic_string();
template<> wstring& wstring::operator=(const wstring&);
}
#include "Gff4/StructReader.h"




// ReadWStringById constructs the returned string in caller-provided storage.
struct ReadText {
    int storage[sizeof(std::wstring) / sizeof(int)];
    __forceinline ReadText(Gff4::StructReader* reader, const std::wstring& fallback, std::wstring*& result) {
        result = (std::wstring*)reader->ReadWStringById(storage, 0xbd3, (void*)&fallback);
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
    std::wstring* result;
    *(std::wstring*)&windName = (ReadText(gff, std::wstring(), result), *result);
}

