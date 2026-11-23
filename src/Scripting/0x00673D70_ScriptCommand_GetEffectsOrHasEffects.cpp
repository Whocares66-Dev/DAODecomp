#include "EffectVectorStorage.h"
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
// Keep the SDK intrinsic declarations separate from the compiler declarations.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

// These headers provide independent partial vector interfaces.
#include <intrin.h>
#define std ScriptArrayContainers
#include "ScriptArray.h"
#undef std
#include "EffectsHolder.h"

class GameObject {
public:
    virtual int vf00();
    virtual int vf04();
    virtual int vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual int vf18();
    virtual int vf1C();
    virtual int vf20();
    virtual int vf24();
    virtual int vf28();
    virtual int vf2C();
    virtual int vf30();
    virtual int vf34();
    virtual int vf38();
    virtual EffectsHolder* GetEffectsHolder();
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushArray(int* param);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
void* operator_new(unsigned int size);
void operator_delete(void* p);

class ScriptCommand {
public:
    int GetEffectsOrHasEffects(int, int);
};

// FUNCTION: 0x00673D70
int ScriptCommand::GetEffectsOrHasEffects(int effectType, int argc)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int type;
    if (g_pVirtualMachine->StackPopInteger(&type) == 0)
        return -639;
    int flag;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (flag == -1)
        flag = 0;
    int creator = -1;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopObject(&creator) == 0)
            return -639;
    }
    int durationType = 0;
    if (argc > 4) {
        if (g_pVirtualMachine->StackPopInteger(&durationType) == 0)
            return -639;
    }
    int effectId = -1;
    if (argc > 5) {
        if (g_pVirtualMachine->StackPopInteger(&effectId) == 0)
            return -639;
    }
    GameObject* go = g_clientExoApp->GetGameObjectById(obj);
    EffectsHolder* holder = 0;
    if (go != 0)
        holder = go->GetEffectsHolder();
    std::vector<void*>* vec = new std::vector<void*>(0);
    if (holder != 0)
        holder->CollectMatchingEffects(vec, type, creator, flag, effectId, durationType);
    if (effectType == 0x2c8) {
        ScriptArray* arr = new ScriptArray(3, vec);
        if (g_pVirtualMachine->StackPushArray((int*)arr) == 0)
            return -638;
        if (arr != 0) {
            arr->~ScriptArray();
            operator_delete(arr);
        }
    } else if (effectType == 0xb1) {
        unsigned int n = ((std::vector<unsigned int>*)vec)->size();
        int r = 0u < n;
        if (g_pVirtualMachine->StackPushInteger(r) == 0)
            return -638;
    }
    if (vec != 0) {
        static_cast<EffectVectorStorage<void*>*>(vec)->_Tidy();
        operator_delete(vec);
    }
    return 0;
}
