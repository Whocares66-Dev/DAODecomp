#include <windows.h>
#include "ECBase/ECString.h"

class ScriptOwner { public: char pad0[0x1748]; int* vals; };
class ScriptDebugger {
public:
    ScriptOwner* owner;
    ECBase::ECString FormatValue(int slot, const ECBase::ECString& type);
};
__forceinline void* operator new(size_t, char* p) throw() { return p; }
struct ValueStorage {
    char bytes[sizeof(ECBase::ECString)];
    __forceinline ValueStorage() { new (bytes) ECBase::ECString(L"{}"); }
    __forceinline ~ValueStorage() { ((ECBase::ECString*)bytes)->ECBase::ECString::~ECString(); }
};
// FUNCTION: 0x00A3E500
ECBase::ECString ScriptDebugger::FormatValue(int slot, const ECBase::ECString& type)
{
    ScriptOwner* vm = (ScriptOwner*)this;
    ValueStorage storage;
    ECBase::ECString& s = *(ECBase::ECString*)storage.bytes;
    char kind[2];
    if (type.size() == 0) return s;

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
        ECBase::ECString* p = (ECBase::ECString*)vm->vals[slot];
        ECBase::ECString::Format(&s, (unsigned short*)L"%c%s%c", 0x22, p->c_str(), 0x22);
    }
    return s;
}


