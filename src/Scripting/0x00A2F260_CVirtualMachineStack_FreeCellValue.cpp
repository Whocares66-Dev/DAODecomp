#include "ScriptArray.h"  // verified class header (tools/adopt.py)
#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    char pad0[0x1968];
    CVirtualMachineCmdImplementer* implementer;
};

namespace std {
    class wstring {
    public:
        ~wstring();
    };
}

void __cdecl operator_delete(void* p);



class CVirtualMachineStack {
public:
    int sp;
    int pad0[2];
    int* tags;
    int* values;
    CVirtualMachine* owner;
    void FreeCellValue(int type, void** cell);
};

// FUNCTION: 0x00A2F260
void CVirtualMachineStack::FreeCellValue(int type, void** cell)
{
    if (type == 5 || type == 0x60) {
        void* p = *cell;
        if (p != 0) {
            ((std::wstring*)p)->~wstring();
            operator_delete(p);
            *cell = 0;
        }
    }
    else {
        if ((unsigned)(type - 0x10) <= 9) {
            if (*cell != 0) {
                CVirtualMachineCmdImplementer* impl = this->owner->implementer;
                reinterpret_cast<void (__thiscall *)(CVirtualMachineCmdImplementer*, int, void*)>((*reinterpret_cast<void***>(impl))[6])(impl, type - 0x10, *cell);
            }
            *cell = 0;
            return;
        }
        if ((type >= 0x40 && type <= 0x59) || type == 0x44) {
            if (*cell != 0) {
                ScriptArray::Delete((ScriptArray*)*cell);
            }
            *cell = 0;
            return;
        }
    }
}
