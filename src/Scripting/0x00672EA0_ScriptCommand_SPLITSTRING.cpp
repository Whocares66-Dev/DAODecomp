// Keep the Windows SDK bit-test declarations separate from intrin.h.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "ECBase/ECString.h"
// ScriptArray publishes its compact vector declaration separately from the STL.
#define vector ScriptArrayVector
#include "ScriptArray.h"
#undef vector

// The command uses the out-of-line string and vector lifetime entry points.
namespace ScriptCommandStorage {
class basic_string : public std::wstring {
public:
    wchar_t stackBuffer[0];
    basic_string();
    ~basic_string();
};
template<class T> class vector : public std::ScriptArrayVector<T> {
public:
    vector(unsigned int count);
    ~vector();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushArray(ScriptArray* p);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SPLITSTRING(int, int);
    int unk0;
    int mode;
};


// FUNCTION: 0x00672EA0
int ScriptCommand::SPLITSTRING(int, int)
{
    ScriptCommandStorage::basic_string s;
    ScriptCommandStorage::vector<int> parts(0u);
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    ((ECBase::ECString*)&s)->Split((void*)L",", &parts);
    ScriptArray* p = new ScriptArray(new std::ScriptArrayVector<float>(0u));
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    if (p != 0) {
        delete p;
    }
    return 0;
}
