#include <windows.h>
#include <xmmintrin.h>

struct __declspec(align(16)) Vector3 {
    float x;
    float y;
    float z;
    float w;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    __forceinline Vector3& operator=(const Vector3& other) { *(__m128*)this = *(__m128*)&other; return *this; }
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

class CScriptLocation {
public:
    CScriptLocation();
    ~CScriptLocation();
    Vector3 pos;
    Vector3 pos2;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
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
    Vector3 pos;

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
    loc->pos = pos;
    loc->unk20 = objVal;
    loc->pos2 = Vector3();
    if (g_pVirtualMachine->StackPushEngineStructure(1, loc) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    loc->~CScriptLocation();
    operator delete(loc);
    return 0;
}


