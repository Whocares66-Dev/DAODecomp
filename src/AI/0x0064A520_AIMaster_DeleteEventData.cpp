class CVirtualMachineScript;

class CVirtualMachine {
public:
    void DeleteScript(CVirtualMachineScript* script);
};

extern CVirtualMachine* g_pVirtualMachine;

class DeletableObject {
public:
    virtual void Release(int freeMemory);
};

#include "AIMaster.h"


// FUNCTION: 0x0064A520
void AIMaster::DeleteEventData(int type, void* data)
{
    if (data != 0) {
        switch (type) {
        case 1:
            g_pVirtualMachine->DeleteScript((CVirtualMachineScript*)data);
            return;
        case 8:
        case 10:
        case 0x13:
        case 0x18:
            ((DeletableObject*)data)->Release(1);
        }
    }
}
