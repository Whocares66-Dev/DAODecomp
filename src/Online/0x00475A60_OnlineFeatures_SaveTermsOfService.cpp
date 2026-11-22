#pragma strict_gs_check(on)
#include "ECFileAccess/FileAccess.h"

// LTCG passes the left operand of std::operator+ in ECX.
struct StringConcat {
    std::wstring FUN_004C3420(const wchar_t* suffix) const;
};
struct NarrowStringStorage {
    unsigned int storage[sizeof(std::wstring) / sizeof(unsigned int)];
    void FUN_004C4140(const char* text);
    explicit NarrowStringStorage(const char* text) { FUN_004C4140(text); }
    std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage); }
    ~NarrowStringStorage() { value().~wstring(); }
};

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const std::wstring& Find(const std::wstring& name);
    std::wstring Path(const std::wstring& name);
};
}

extern int DAT_00AF0440;
extern int DAT_00AF0454;

class OnlineFeatures {
public:
    void SaveTermsOfService(void* text);
};

// FUNCTION: 0x00475A60
void OnlineFeatures::SaveTermsOfService(void* text)
{
    std::wstring full = reinterpret_cast<const StringConcat&>(ECFileAccess::Aliases::Get()->Find(L"OPTIONS")).FUN_004C3420(L"TOS.txt");
    ECFileAccess::FileAccess* file = new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(full), DAT_00AF0440, DAT_00AF0454, 2);
    if (file != 0) {
        if (file->handle != INVALID_HANDLE_VALUE) {
            NarrowStringStorage data((const char*)text);
            file->Write(text, data.value().size, 1);
        }
        delete file;
    }
}
