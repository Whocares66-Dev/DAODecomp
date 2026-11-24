#include "ScriptArray.h"
#include "CVirtualMachineStack.h"
#include "CVirtualMachineCmdImplementer.h"
#include "ECBase/ECString.h"

class CVirtualMachine {
public:
    char pad0[0x1968];
    CVirtualMachineCmdImplementer* implementer;  // +0x1968
};

// FUNCTION: 0x00A2D4E0
void CVirtualMachineStack::CopyValue(int tag, void* source, void* destination)
{
    void* pvVar1;
    if (tag == 5 || tag == 0x60) {
        *(ECBase::ECString**)destination = new ECBase::ECString(**(ECBase::ECString**)source);
        return;
    }
    else if ((unsigned)(tag - 0x10) <= 9) {
        CVirtualMachineCmdImplementer* impl = this->owner->implementer;
        pvVar1 = impl->CopyGameDefinedStructure(tag - 0x10, *(void**)source);
    }
    else {
        if ((tag >= 0x40 && tag <= 0x59) || tag == 0x44) {
            void* sa = new ScriptArray(*(*(ScriptArray**)source));
            *(void**)destination = sa;
            return;
        }
        void* v = *(void**)source;
        *(void**)destination = v;
        return;
    }
    *(void**)destination = pvVar1;
}
