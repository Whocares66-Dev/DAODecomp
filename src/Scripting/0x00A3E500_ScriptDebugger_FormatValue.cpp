#include <windows.h>
#pragma inline_depth(0)
#define __forceinline __declspec(noinline)
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef __forceinline

class ScriptOwner { public: char pad0[0x1748]; int* vals; };
class ScriptDebugger {
public:
    ScriptOwner* owner;
    std::wstring FormatValue(int slot, const std::wstring& type);
};
__forceinline void* operator new(size_t, char* p) throw() { return p; }
struct ValueStorage {
    char bytes[sizeof(std::wstring)];
    __forceinline ValueStorage() { new (bytes) std::wstring(L"{}"); }
    __forceinline ~ValueStorage() { ((std::wstring*)bytes)->std::wstring::~basic_string(); }
};
// FUNCTION: 0x00A3E500
std::wstring ScriptDebugger::FormatValue(int slot, const std::wstring& type)
{
    ScriptOwner* vm = (ScriptOwner*)this;
    ValueStorage storage;
    std::wstring& s = *(std::wstring*)storage.bytes;
    char kind[2];
    if (type._Mysize == 0) return s;

    WideCharToMultiByte(0, 0, (type._Myres >= 8 ? type.heap : type.buffer), 2, kind, 2, 0, 0);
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
        ECBase::ECString::Format(&s, (unsigned short*)L"%c%s%c", 0x22, (p->_Myres >= 8 ? p->heap : p->buffer), 0x22);
    }
    return s;
}


