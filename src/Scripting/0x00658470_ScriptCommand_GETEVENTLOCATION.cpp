#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <xmmintrin.h>
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)

struct __declspec(align(16)) VectorStorage {
    Vector3f value;
    VectorStorage() {}
    __forceinline VectorStorage& operator=(const VectorStorage& other) { *(__m128*)this = *(__m128*)&other; return *this; }
};

#include "Stub.h"

class CDataArrays {
public:
    virtual ~CDataArrays();
    char pad0[0x14];
    int* vectors;
    int pad1[2];
    int objectId;
    Vector3* GetVector(unsigned int index);
};



class CCObject {
public:
    char pad0[0x254];
    unsigned int areaId;
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00658470
int ScriptCommand::GETEVENTLOCATION(int, int)
{
    CDataArrays* arr;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&arr) == 0)
        return -639;
    int idx;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    VectorStorage pos;

    int* vecs = arr->vectors;
    if (vecs != 0) {
        int count = vecs[1];
        if (count > idx)
            *(__m128*)&pos = *(__m128*)arr->GetVector(idx);
    }
    unsigned int id = arr->objectId;
    unsigned int objVal = 0;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        objVal = obj->areaId;
    CScriptLocation* loc = new CScriptLocation();
    *reinterpret_cast<VectorStorage*>(&loc->position) = pos;
    loc->area = objVal;
    *reinterpret_cast<VectorStorage*>(&loc->orientation) = VectorStorage();
    if (g_pVirtualMachine->StackPushEngineStructure(1, loc) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    reinterpret_cast<Stub*>(loc)->NoOp();
    operator delete(loc);
    return 0;
}


