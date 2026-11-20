#include <windows.h>
namespace std {
struct wstring {
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; } data;
    unsigned size;
    unsigned capacity;
    const wchar_t* c_str() const { return capacity >= 8 ? data.ptr : data.buf; }
};
}
extern const wchar_t* DAT_00BF4890;
// FUNCTION: 0x004E1CD0
int __stdcall WriteIniString(const std::wstring& value, const std::wstring& file, const std::wstring& section, const std::wstring& key)
{
    const wchar_t* str = DAT_00BF4890;
    if (value.size) str = value.c_str();
    const wchar_t* filename = file.c_str();
    const wchar_t* keyname = key.c_str();
    const wchar_t* appname = section.c_str();
    return WritePrivateProfileStringW(appname, keyname, str, filename) != 0;
}
