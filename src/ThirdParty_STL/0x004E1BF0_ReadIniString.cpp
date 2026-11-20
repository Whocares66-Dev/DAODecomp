#include <windows.h>
namespace ECBase {
class ECString {
public:
    char pad0[4];
    union { wchar_t buffer[8]; const wchar_t* ptr; };
    unsigned int length;
    unsigned int capacity;
    const wchar_t* c_str() const { if (capacity >= 8) return ptr; return buffer; }
    ECString* Assign(const wchar_t*);
    bool operator==(const wchar_t*);
};
}
extern const wchar_t* DAT_00BF4890;
// FUNCTION: 0x004E1BF0
bool __stdcall ReadIniString(ECBase::ECString* out, const ECBase::ECString* file, const ECBase::ECString* section, const ECBase::ECString* key)
{
    wchar_t buffer[256];
    DWORD length = GetPrivateProfileStringW(section->c_str(), key->c_str(), L"", buffer, 512, file->c_str());
    if (length == 255 || length == 254) return false;
    out->Assign(buffer);
    if (*out == DAT_00BF4890) out->Assign(L"");
    return length > 0 ? 1 : 0;
}

