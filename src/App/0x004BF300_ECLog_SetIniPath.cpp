#include <wchar.h>
namespace std {
class wstring {
public:
    int unk0;
    union { wchar_t* ptr; wchar_t buf[8]; };
    unsigned int length, capacity;
    const wchar_t* c_str() const { return capacity >= 8 ? ptr : buf; }
};
}
namespace ECLog {
void __stdcall SetIniPath(const std::wstring& path);
extern wchar_t s_iniPath[260];
}
// FUNCTION: 0x004BF300
void __stdcall ECLog::SetIniPath(const std::wstring& path)
{
    unsigned int count = path.length;
    if (count > 0x104) count = 0x104;
    wcsncpy(s_iniPath, path.c_str(), count);
}

