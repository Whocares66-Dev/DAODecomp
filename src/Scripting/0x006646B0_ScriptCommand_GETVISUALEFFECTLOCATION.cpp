#include <xmmintrin.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)

class CDataArrays {
public:
    virtual ~CDataArrays();
    int pad[8];
    int type;
    __m128* GetVector(unsigned int index);
    int GetObject(unsigned int index);
};

class CClientExoApp {
public:
    unsigned GetAreaById(unsigned int id);
    CGameObject* GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, int* out);
    int StackPushEngineStructure(int a, int b);
};

class Stub {
public:
    void NoOp();
};

void operator_delete(void* p);

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETVISUALEFFECTLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006646B0
int ScriptCommand::GETVISUALEFFECTLOCATION(int, int)
{
    CScriptLocation* loc = new CScriptLocation();
    CDataArrays* arr;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (int*)&arr) == 0)
        return -639;
    if (arr != 0 && arr->type == 4) {
        unsigned id = arr->GetObject(0);
        __m128 pos;
        __m128 dir;
        if (g_clientExoApp->GetAreaById(id) != 0) {
            pos = *arr->GetVector(0);
            dir = *arr->GetVector(1);
        } else {
            CGameObject* o = g_clientExoApp->GetGameObjectById(id);
            if (o == 0)
                goto push;
            unsigned char* d = (unsigned char*)o->vf18();
            if (d == 0)
                goto push;
            pos = *(__m128*)(d + 0x120);
            dir = *(__m128*)(d + 0x130);
            id = *(unsigned*)(d + 0x254);
        }
        if (id != 0) {
            loc->area = id;
            *(__m128*)&loc->orientation = dir;
            *(__m128*)&loc->position = pos;
        }
    }
push:
    if (g_pVirtualMachine->StackPushEngineStructure(1, (int)loc) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    if (loc != 0) {
        ((Stub*)loc)->NoOp();
        operator_delete(loc);
    }
    return 0;
}
