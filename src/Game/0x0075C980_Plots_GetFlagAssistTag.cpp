#include "Gff4/StructReader.h"

#define wstring native_wstring
#include <string>
#undef wstring

namespace std {
template<> __declspec(noinline) native_wstring::basic_string();
template<> __declspec(noinline) native_wstring::~basic_string();
}
typedef char CheckStringSize[(sizeof(std::native_wstring) == sizeof(std::wstring)) ? 1 : -1];

// Own a string constructed directly into return storage by the reader.
struct FlagAssistTag {
    __declspec(align(4)) char storage[sizeof(std::wstring)];
    FlagAssistTag(class Plots* plots, unsigned int plot, int flag, unsigned int index, Gff4::StructReader& buf, std::native_wstring& defaultValue);
    ~FlagAssistTag() { reinterpret_cast<std::wstring*>(storage)->~basic_string(); }
private:
    FlagAssistTag(const FlagAssistTag&);
    friend class Plots;
};

class Plots {
public:
    Gff4::StructReader* GetFlagAssistStruct(void* out, unsigned int plotIndex, int flagId, unsigned int index);
    FlagAssistTag GetFlagAssistTag(unsigned int plot, int flag, unsigned int index);
};

__forceinline FlagAssistTag::FlagAssistTag(Plots* plots, unsigned int plot, int flag, unsigned int index, Gff4::StructReader& buf, std::native_wstring& defaultValue)
{
    plots->GetFlagAssistStruct(&buf, plot, flag, index)->ReadWStringById(storage, 0x32dc, &defaultValue);
}

// FUNCTION: 0x0075C980
FlagAssistTag Plots::GetFlagAssistTag(unsigned int plot, int flag, unsigned int index)
{
    Gff4::StructReader buf;
    return FlagAssistTag(this, plot, flag, index, buf, std::native_wstring());
}
