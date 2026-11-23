#include <windows.h>
namespace std {
class wstring { public: int unk0; union { wchar_t buf[8]; wchar_t* ptr; } storage; unsigned int size; unsigned int capacity; wstring(const wchar_t*); ~wstring(); wstring operator+(const wstring&) const; };
template<class K, class V> class map { public: unsigned char insert(const K&, const V&); };
}
class String { public: std::wstring ToLowerAscii(); };
namespace ECFileAccess { class Aliases { public: static Aliases* Get(); std::wstring Path(const std::wstring&); }; }
#define std CursorMapStorage
#include "NamedWStringMap.h"
#undef std
namespace Eclipse { class PlatformWin32 { public: void LoadCursorFile(String*); char pad0[0x64]; NamedWStringMap cursors; }; }
// FUNCTION: 0x00415740
void Eclipse::PlatformWin32::LoadCursorFile(String* name) {
    std::wstring file = ECFileAccess::Aliases::Get()->Path(std::wstring(L"CURSORS:") + name->ToLowerAscii());
    const wchar_t* path = file.storage.ptr;
    if (file.capacity < 8) path = file.storage.buf;
    unsigned int cursor = (unsigned int)LoadImageW(NULL, path, 2, 0, 0, 0x10);
    if (!cursor) GetLastError();
    reinterpret_cast<std::map<std::wstring, unsigned int>&>(cursors.map).insert(name->ToLowerAscii(), cursor);
}


