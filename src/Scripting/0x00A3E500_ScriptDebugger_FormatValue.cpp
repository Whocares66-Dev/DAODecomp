#include <windows.h>
namespace std {
class wstring {
public:
    int allocator;
    union { wchar_t buf[8]; wchar_t* ptr; } storage;
    unsigned int size, capacity;
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    const wchar_t* c_str() const { return capacity >= 8 ? storage.ptr : storage.buf; }
};
}
namespace ECBase { class ECString { public: static void __cdecl Format(void*, unsigned short*, ...); }; }
class ScriptOwner { public: char pad0[0x1748]; int* vals; };
class ScriptDebugger {
public:
    ScriptOwner* owner;
    std::wstring FormatValue(int slot, const std::wstring& type);
};
// FUNCTION: 0x00A3E500
std::wstring ScriptDebugger::FormatValue(int slot, const std::wstring& type)
{
    ScriptOwner* vm = (ScriptOwner*)this;
    std::wstring s(L"{}");
    if (type.size == 0) return s;
    char kind[2];
    WideCharToMultiByte(0, 0, type.c_str(), 2, kind, 2, 0, 0);
    if (kind[0] == 'i')
        { vm = *(ScriptOwner**)vm; ECBase::ECString::Format(&s, (unsigned short*)L"%d", vm->vals[slot]); }
    else if (kind[0] == 'f') {
        vm = *(ScriptOwner**)vm;
        ECBase::ECString::Format(&s, (unsigned short*)L"%f", (double)*(float*)&vm->vals[slot]);
    } else if (kind[0] == 'o') {
        vm = *(ScriptOwner**)vm;
        ECBase::ECString::Format(&s, (unsigned short*)L"%08x", vm->vals[slot]);
    } else if (kind[0] == 's') {
        vm = *(ScriptOwner**)vm;
        std::wstring* p = (std::wstring*)vm->vals[slot];
        ECBase::ECString::Format(&s, (unsigned short*)L"%c%s%c", 0x22, p->c_str(), 0x22);
    }
    return s;
}


