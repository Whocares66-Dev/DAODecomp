#include <windows.h>
#undef GetObject

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CDataArrays {
public:
    virtual ~CDataArrays();
    int GetInteger(unsigned int index);
    float GetFloat(unsigned int index);
    int GetObject(unsigned int index);
    std::wstring* GetString(unsigned int index);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
    int StackPushFloat(float value);
    int StackPushString(std::wstring* s);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GetEffectValue(int id, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00651270
int ScriptCommand::GetEffectValue(int id, int)
{
    CDataArrays* arr = 0;
    unsigned int idx;
    float f;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (int*)&arr) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int*)&idx) == 0)
        return -639;
    if (id == 0x2ab) {
        int v = -1;
        if (arr)
            v = arr->GetInteger(idx);
        if (g_pVirtualMachine->StackPushInteger(v) == 0)
            return -638;
    } else if (id == 0x2ad) {
        f = -1.0f;
        if (arr)
            f = arr->GetFloat(idx);
        if (g_pVirtualMachine->StackPushFloat(f) == 0)
            return -638;
    } else if (id == 0x2af) {
        int v = -1;
        if (arr)
            v = arr->GetObject(idx);
        if (g_pVirtualMachine->StackPushObject(v) == 0)
            return -638;
    } else if (id == 0x2b1) {
        std::wstring s;
        if (arr) {
            std::wstring* p = arr->GetString(idx);
            s = *p;
        }
        if (g_pVirtualMachine->StackPushString(&s) == 0)
            return -638;
    }
    if (arr)
        delete arr;
    return 0;
}
