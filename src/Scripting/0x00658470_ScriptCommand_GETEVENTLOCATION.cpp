#include <windows.h>
#include <xmmintrin.h>
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)

struct __declspec(align(16)) VectorStorage {
    Vector3 value;
    float padding;
    VectorStorage() {}
    __forceinline VectorStorage& operator=(const VectorStorage& other) { *(__m128*)this = *(__m128*)&other; return *this; }
};

class Stub {
public:
    void NoOp();
};

class CDataArrays {
public:
    virtual ~CDataArrays();
    char pad0[0x14];
    int* vectors;
    int pad1[2];
    int objectId;
    Vector3* GetVector(unsigned int index);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, CDataArrays** out);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, CScriptLocation* b);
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

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RANDOM(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int GETCOMMANDBYINDEX(int, int);
    int SETWORLDMAPLOCATIONSTATUS(int, int);
    int PLAYOVERLAYANIMATION(int, int);
    int SETEVENTINTEGER(int, int);
    int SETCOMMANDFLOAT(int, int);
    int SETEVENTLOCATION(int, int);
    int SETEVENTSTRING(int, int);
    int SETEVENTRESOURCE(int, int);
    int SETLOCATION(int, int);
    int GETEVENTRESOURCE(int, int);
    int SETABILITYRESULT(int, int);
    int REGISTEREVENTLISTENER(int, int);
    int GETM2DAROWIDFROMROWINDEX(int, int);
    int GETEVENTLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00658470
int ScriptCommand::GETEVENTLOCATION(int, int)
{
    CDataArrays* arr;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &arr) == 0)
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


