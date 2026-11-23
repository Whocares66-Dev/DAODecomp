#include "ECBase/ECString.h"
#include <vector>
#include <map>
// Keep the ConsoleFunc header's standalone string declaration separate from VC8 STL.
#define std ConsoleFuncStd
#include "Console/ConsoleFunc.h"
#undef std

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
};
}

namespace Console { class Console; }
struct Iter {
    std::map<std::wstring, ::Console::ConsoleFunc*>::const_iterator it;
    bool valid;
    ::Console::ConsoleFunc*& get(Console::Console* c);
};

namespace Console {
class Console {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void* vfunction4(void* text, int flag);
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12(void* text, int channel, int flag, float seconds);
    std::map<std::wstring, ::Console::ConsoleFunc*> funcs;
    char pad1[0xdc - 0x4 - sizeof(std::map<std::wstring, ::Console::ConsoleFunc*>)];
    ECBase::ECDynArray<ConsoleFunc*> unkDC;
    void FindMatchingFunctions(ECBase::ECString* prefix);
};
}

__forceinline ::Console::ConsoleFunc*& Iter::get(Console::Console* c)
{
    return valid ? (::Console::ConsoleFunc*&)it->second : *(::Console::ConsoleFunc**)((char*)c + 0x2c);
}

// FUNCTION: 0x00843A00
void Console::Console::FindMatchingFunctions(ECBase::ECString* prefix)
{
    unsigned n = prefix->size();
    unkDC.Clear(false);
    ::Console::ConsoleFunc* f = 0;
    Iter w;
    std::map<std::wstring, ::Console::ConsoleFunc*>& m = funcs;
    if (m.size() != 0) {
        w.it = m.begin();
        w.valid = true;
        for (;;) {
            f = w.get(this);
            if (f) {
                const ConsoleFuncStd::wstring& name = f->vf0C();
                ECBase::ECString* s = (ECBase::ECString*)&name;
                if (s->PrefixEqualsNoCase(prefix, n) == true) {
                    unkDC.push_back(f);
                }
            }
            if (!w.valid) break;
            ++w.it;
            if (w.it == m.end() || !w.valid) break;
        }
    }
}
