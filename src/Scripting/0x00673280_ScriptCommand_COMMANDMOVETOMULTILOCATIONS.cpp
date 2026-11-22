#include <windows.h>

namespace Math { struct __declspec(align(16)) Vector4f { float x, y, z, w; }; }

// Isolate incompatible auxiliary declarations in the standalone headers.
#define Command CommandPoolHeaderCommand
#define GetAt GetAt(unsigned int index); void DeleteAll(bool freeStorage); __forceinline T* UnusedGetAt
#include "CommandPool.h"
#undef GetAt
#undef Command

#define RC_INVOKED
#define vector ScriptArrayHeaderVector
#include "ScriptArray.h"
#undef vector
#undef RC_INVOKED

#pragma push_macro("small")
#undef small
#define vector CommandHeaderVector
// Supplement methods absent from this header without replacing its class layout.
#define DefineSaveStruct DefineSaveStruct(void* templateSet); void SetVector(unsigned int index, Math::Vector4f* value); void SetInteger(unsigned int index, int value); void SetFlag(unsigned int index, int value); static unsigned int __cdecl UnusedDefineSaveStruct
#include "Command.h"
#undef DefineSaveStruct
#undef vector
#pragma pop_macro("small")

// The executable uses an out-of-line instantiation for pointer lookup.
namespace ECBase { template<> void* ECDynArray<float*>::At(unsigned int index); }
void operator_delete(void* p);

class AIMaster {
public:
    char pad0[0x6c];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopArray(ScriptArray** a);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int COMMANDMOVETOMULTILOCATIONS(int, int);
};

// FUNCTION: 0x00673280
int ScriptCommand::COMMANDMOVETOMULTILOCATIONS(int, int)
{
    CDataArrays* data = 0;
    ScriptArray* arr = 0;
    if (g_pVirtualMachine->StackPopArray(&arr) == 0)
        return -639;
    int b;
    ECBase::ECDynArray<float*>* elems;
    int a;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    int c = 0;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;

    int count = arr->Size();
    elems = (ECBase::ECDynArray<float*>*)arr->GetStructureVector();
    AIMaster* master = g_clientExoApp->aiMaster;
    CommandPool* handler = master->commandHandler;
    Command* cmd = 0;
    if (handler != 0) {
        Command* current = reinterpret_cast<Command*>(handler->New());
        cmd = current;
        data = new CDataArrays();
        current->SetType(0x16);
        current->data = data;
        for (int i = 0; i < count; ++i) {
            float* p = *static_cast<float**>(elems->At(i));
            if (p != 0) {
                Math::Vector4f v;
                v.x = p[0];
                v.y = p[1];
                v.z = p[2];
                data->SetVector(i + 5, &v);
            }
        }
        data->SetInteger(4, count);
        if (b >= count)
            b = count - 1;
        data->SetInteger(5, b);
        data->SetInteger(6, b);
        data->SetFlag(1, a);
        data->SetFlag(0xf, c);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)cmd) == 0)
        return -638;
    if (elems != 0)
        elems->DeleteAll(false);
    if (arr != 0) {
        ScriptArray* old = arr;
        old->~ScriptArray();
        operator_delete(old);
        arr = 0;
    }
    // Legacy callers also pass the unused pool receiver in ECX.
    typedef void (__thiscall *ReleaseWithReceiver)(CommandPool*, void*);
    reinterpret_cast<ReleaseWithReceiver>(&CommandPool::ReleaseCommand)((CommandPool*)this, &cmd);
    return 0;
}


