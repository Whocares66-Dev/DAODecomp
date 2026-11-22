
// best attempt, score 16 (0 = match), Claude Haiku 5.5: score 16 (9 checks). Full control flow, EH frame, cookie, all branch layouts, operator_new sizes (0x1c wstring pad[7], 8 ScriptArray pad[2]) and the implementer vcall (slot 8 = CopyGameDefinedStructure, this->owner->implementer at 0x1968) match. Remaining 16 bytes: register swap ecx/edx in the three source/destination loads (wstring copy, ScriptArray copy, null-store paths: original loads source into edx/ecx opposite to mine, and destination in edx where mine uses ecx; plain-copy path swaps eax/ecx too). Tried: local pointer temp for wstring source (worse, 181), reordering the plain copy via a local (no change). Suspect declaration/first-use order of destination vs source, or a different ScriptArray/wstring deref shape.
#include "ScriptArray.h"  // verified class header (tools/adopt.py)
#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)
class CVirtualMachine;
class CVirtualMachineCmdImplementer;

namespace std {
    class wstring {
    public:
        int pad[7];
        wstring(const wstring& other);
    };
}




class CVirtualMachine {
public:
    char pad0[0x1968];
    CVirtualMachineCmdImplementer* implementer;
};

class CVirtualMachineStack {
public:
    int sp;
    int pad0[2];
    int* tags;
    int* values;
    CVirtualMachine* owner;
    void CopyValue(int tag, void* source, void* destination);
};

// FUNCTION: 0x00A2D4E0
void CVirtualMachineStack::CopyValue(int tag, void* source, void* destination)
{
    void* pvVar1;
    if (tag == 5 || tag == 0x60) {
        *(std::wstring**)destination = new std::wstring(**(std::wstring**)source);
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

