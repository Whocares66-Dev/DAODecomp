#include "ScriptArray.h"
#include "CVirtualMachineStack.h"
#include "CVirtualMachineCmdImplementer.h"
#include "ECBase/ECString.h"

class CVirtualMachine {
public:
    char pad0[0x1968];
    CVirtualMachineCmdImplementer* implementer;  // +0x1968
};

// FUNCTION: 0x00A2F260
void CVirtualMachineStack::FreeCellValue(int type, void** cell)
{
    if (type == 5 || type == 0x60) {
        void* p = *cell;
        if (p != 0) {
            delete (ECBase::ECString*)p;
            *cell = 0;
        }
    }
    else {
        if ((unsigned)(type - 0x10) <= 9) {
            if (*cell != 0) {
                CVirtualMachineCmdImplementer* impl = this->owner->implementer;
                impl->DestroyGameDefinedStructure(type - 0x10, *cell);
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
