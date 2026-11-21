// Candidate for 0x00703A00 ScriptVarTable::CreateVariable.

#include "CScriptLocation.h"  // verified class header (tools/adopt.py)
class ScriptVariable;
inline void* operator new(unsigned int, void* p) { return p; }

namespace std {
template<class T> class vector {
public:
    vector();
    void _Tidy() throw() {
        if (first) {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
    ~vector() { _Tidy(); }
    void push_back(T* value);
    int alloc;
    T* first;
    T* last;
    T* end;
};
class wstring {
public:
    wstring();

    int pad[7];
};
}

void operator delete(void*);
void* operator_new(unsigned int size);

namespace ECBase {
class ECString : public std::wstring {};
template<class T> class ECDynArray {
public:
    T* Back();
};
}


class CScriptEvent { public: CScriptEvent(); int pad[20]; };
class Command { public: Command(); int pad[5]; };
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
    std::vector<ScriptVariable> byType[13];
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

