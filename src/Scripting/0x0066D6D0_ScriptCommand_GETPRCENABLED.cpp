#include "ECBase/ECString.h"
#include "ScriptCommand.h"
#pragma inline_depth(0)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Retain the original string cleanup exception bookkeeping.
#define throw(...)
#include "ECBase/ECString.h"
#undef throw

namespace ECBase {

struct AddInRecord {
    char pad0[0x1c];
    ECString name;
    char pad38[0x15d - 0x38];
    unsigned char unk15D;
    unsigned char unk15E;
    unsigned char unk15F;
    char pad1[0x175 - 0x160];
    unsigned char unk175;
    unsigned char unk176;
    char pad2[0x2a4 - 0x177];
};

template<class T>
class ECDynArray {
public:
    unsigned int GetCount();
    int unk0;
    T* first;
    T* last;
    static T s_default;
    __forceinline T* AtReload(unsigned int i)
    {
        if (first) {
            unsigned n = (unsigned)(last - first);
            if (i < n) {
                _ReadWriteBarrier();
                return first + i;
            }
        }
        return &s_default;
    }
    __forceinline T* At(unsigned int i)
    {
        if (first) {
            unsigned n = (unsigned)(last - first);
            if (i < n) {
                return first + i;
            }
        }
        return &s_default;
    }
};

}

class EclipseGame {
public:
    static EclipseGame* Get();
    ECBase::ECDynArray<ECBase::AddInRecord>* GetAddInManager();
};

class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;



class ScopedPrcName : public ECBase::ECString {
    wchar_t stackBuffer[0];
public:
    __forceinline ScopedPrcName() : ECBase::ECString() {}
    __forceinline ~ScopedPrcName() {}
};

// FUNCTION: 0x0066D6D0
int ScriptCommand::GETPRCENABLED(int, int)
{
    unsigned int value = 0;
    ScopedPrcName name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    ECBase::ECDynArray<ECBase::AddInRecord>* mgr = EclipseGame::Get()->GetAddInManager();
    unsigned int i = 0;
    if (i < mgr->GetCount()) {
        do {
            ECBase::AddInRecord* rec = mgr->AtReload(i);
            if (rec->name == *(ECBase::ECString*)&name) {
                value = mgr->At(i)->unk15D;
                if (mgr->AtReload(i)->unk15E != 0) {
                    if (mgr->AtReload(i)->unk15F == 0)
                        value = 0;
                }
                if (mgr->AtReload(i)->unk175 != 0) {
                    if (mgr->AtReload(i)->unk176 != 0)
                        break;
                }
                value = 0;
                break;
            }
            ++i;
        } while (i < mgr->GetCount());
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}

