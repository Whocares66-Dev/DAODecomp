class CVirtualMachineCmdImplementer {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void DestroyGameDefinedStructure(int type, void* value);
};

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

class ScriptArray {
public:
    static void __stdcall Delete(ScriptArray* array);
};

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
