// Candidate for 0x00703A00 ScriptVarTable::CreateVariable.

#include "CScriptLocation.h"  // verified class header (tools/adopt.py)
// Isolate Command's legacy standard-library declarations from the real STL.
#define std CommandHeaderStd
#include "Command.h"  // verified class header (tools/adopt.py)
#undef std
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Both empty base constructors fold to 0x004C0D90. Keep them out of line:
// their bodies must remain opaque here to preserve new-expression EH states.
// These are declarations of the real STL constructors, not replacement bodies.
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string();
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string();
// Inline only the derived wrapper, as in the original type-12 allocation.
// The real pool-string base constructor still performs initialization.
__forceinline ECBase::ECString::ECString() {}
class ScriptVariable;

template<class T> class ScriptVariableArray {
public:
    ScriptVariableArray();
    void _Tidy() throw() {
        if (first) {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
    ~ScriptVariableArray() { _Tidy(); }
    void push_back(T* value);
    int alloc;
    T* first;
    T* last;
    T* end;
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* Back();
};
}

class CScriptEvent { public: CScriptEvent(); int pad[20]; };
class CGameEffect { public: CGameEffect(int); int pad[31]; };

class ScriptVariable {
public:
    unsigned nameLo;
    unsigned nameHi;
    unsigned char type;
    void* ptr;
};

struct CreateLocal {
    ScriptVariable v;
    volatile unsigned char flag;
};

class ScriptVarTable {
public:
    void CreateVariable(void* name, unsigned char type);
    ScriptVariableArray<ScriptVariable> byType[13];
};

// FUNCTION: 0x00703A00
void ScriptVarTable::CreateVariable(void* name, unsigned char type)
{
    ScriptVarTable* self = this;
    CreateLocal loc;
    loc.v.nameLo = ((unsigned*)name)[0];
    loc.v.nameHi = ((unsigned*)name)[1];
    loc.v.type = type;
    loc.v.ptr = 0;
    loc.flag = 0;
    switch (type) {
    case 3:
        loc.v.ptr = new std::wstring();
        break;
    case 5:
        loc.v.ptr = new CScriptLocation();
        break;
    case 8:
        loc.v.ptr = new CScriptEvent();
        break;
    case 9:
        loc.v.ptr = new Command();
        break;
    case 10:
        loc.v.ptr = new CGameEffect(0);
        break;
    case 11:
        loc.v.ptr = new CGameEffect(0);
        break;
    case 12: {
        loc.v.ptr = new ECBase::ECString();
        break;
    }
    }
    byType[type].push_back(&loc.v);
    reinterpret_cast<ECBase::ECDynArray<ScriptVariable>*>(&byType[type])->Back();
}
