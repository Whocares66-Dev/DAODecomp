#include "ScriptArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<> class vector<unsigned int> {
public:
    int unk0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;

    vector(unsigned int count);
    vector(void* other);
    __forceinline unsigned int size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    static unsigned int s_default;
    __forceinline unsigned int& checked(unsigned int i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline unsigned int* At(unsigned int i) {
        if (i < size())
            return &checked(i);
        return &s_default;
    }
    void _Tidy() throw();
    void push_back(const unsigned int& v);
    ~vector() { _Tidy(); }
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushArray(ScriptArray* param);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    void* GetAddress_0x4();
};

class CCItem {
public:
    int pad[0x158 / 4];
    Stub* unk158;
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

void __cdecl operator_delete(void* p);

class ScriptCommand {
public:
    static int __stdcall GETITEMVFXS(int, int);
};

// FUNCTION: 0x00673BE0
int __stdcall ScriptCommand::GETITEMVFXS(int, int)
{
    std::vector<unsigned int> vfxIds(0u);
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0 && item->unk158 != 0) {
        std::vector<unsigned int> effects(item->unk158->GetAddress_0x4());
        for (unsigned int i = 0; i < effects.size(); ++i) {
            char* e = (char*)*effects.At(i);
            if (e != 0 && *(int*)(e + 0x24) == 4) {
                unsigned int value = *(unsigned int*)(e + 0x20);
                vfxIds.push_back(value);
            }
        }
    }
    ScriptArray* param = new ScriptArray(&vfxIds);
    if (g_pVirtualMachine->StackPushArray(param) == 0)
        return -638;
    if (param != 0) {
        param->~ScriptArray();
        operator_delete(param);
    }
    return 0;
}
