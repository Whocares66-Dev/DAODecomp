#include <xstring>
// The conversion used here is absent from the shared class header.
#define AssignInt(a,b) AssignInt(a,b); void* FromLong(long, const wchar_t*)
#pragma push_macro("throw")
// Preserve the original out-of-line wide-string destructor call.
#define throw(...) ; void unusedDestructorBody() __pragma(pop_macro("throw"))
#pragma auto_inline(off)
#include "ECBase/ECString.h"
#pragma auto_inline(on)
#undef AssignInt

// Own the string initialized by FromLong without default-constructing it first.
struct IntegerString {
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
    __forceinline IntegerString(long value) {
        ((ECBase::ECString*)this)->FromLong(value, 0);
    }
    __forceinline ~IntegerString() { ((std::wstring*)this)->~basic_string(); }
};

class CVirtualMachine {
public:
    int StackPopInteger(long* out);
    int StackPushString(std::wstring* s);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int INTTOSTRING(int id, int nArgs);
};

// FUNCTION: 0x006D2C60
int ClientScriptCommand::INTTOSTRING(int id, int nArgs)
{
    long value;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return -0x27f;
    IntegerString s(value);
    if (g_VirtualMachine->StackPushString((std::wstring*)&s) == 0) {
        return -0x27e;
    }
    return 0;
}
