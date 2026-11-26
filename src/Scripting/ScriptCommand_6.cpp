#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <string>
#include "EclipseGame.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include <math.h>

template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();

class OnlineFeatures {
public:
    void ForScript_UpdateOnlineStatistic(std::wstring a, int b, int c, float d, std::wstring e);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual CCObject* vf18();
    void SetOrientation(const __m128* v);
};

class CClientExoApp {
public:
    CCObject* GetGameObjectById(int id);
};

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};
extern CClientExoApp* g_clientExoApp;

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)



class Stub {
public:
    float x;
    float y;
    float z;
    int pad[5];
    int area;
    ~Stub();
};

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class EngineStructure {
public:
    virtual void Release(int);
    int pad[8];
    int unk24;
};

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetVector(unsigned int index, void* value);
};

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

class StubBase {
public:
    void NoOp();
};

// From src/Scripting/0x00651EC0_ScriptCommand_UPDATESTAT.cpp
// FUNCTION: 0x00651EC0
int ScriptCommand::UPDATESTAT(int, int)
{
    std::wstring s1;
    std::wstring s2;
    float f = 0.0f;
    int i1;
    int i2;
    if (g_pVirtualMachine->StackPopString((ECBase::ECString *)&s1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&i1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&i2) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString((ECBase::ECString *)&s2) == 0)
        return -639;
    if (EclipseGame::Get() != 0) {
        EclipseGame::Get()->GetOnlineFeatures()->ForScript_UpdateOnlineStatistic(s1, i1, i2, f, s2);
    }
    return 0;
}

// From src/Scripting/0x00655340_ScriptCommand_SETORIENTATION.cpp
// FUNCTION: 0x00655340
int ScriptCommand::SETORIENTATION(int, int)
{
    int obj;
    Vector3 v;
    Vector3 tmp;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&v.x) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetGameObjectById(obj);
    if (o != 0) {
        if (o->vf18() != 0) {
            CCObject* p = o->vf18();
            if (p != 0) {
                if (p->vf18() != 0) {
                    *(__m128*)&v = *(__m128*)Vector3::Normalized(&tmp, &v);
                    p->SetOrientation((const __m128*)&v);
                }
            }
        }
    }
    return 0;
}

// From src/Scripting/0x00655B70_ScriptCommand_GETDISTANCEBETWEENLOCATIONS.cpp
// FUNCTION: 0x00655B70
int ScriptCommand::GETDISTANCEBETWEENLOCATIONS(int, int)
{
    struct {
        Vec4 vb;
        Vec4 va;
    } p;
    Stub* a;
    Stub* b;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int*)&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(int*)&b) == 0)
        return -639;
    float d = -1.0f;
    if (a->area == b->area)
    {
        p.va.x = a->x;
        p.va.y = a->y;
        p.va.z = a->z;
        float bx = b->x;
        _WriteBarrier();
        __m128 m1 = _mm_load_ps(&p.va.x);
        p.vb.x = bx;
        p.vb.y = b->y;
        p.vb.z = b->z;
        _mm_store_ps(&p.va.x, _mm_sub_ps(_mm_load_ps(&p.vb.x), m1));
        d = sqrtf(p.va.y * p.va.y + p.va.x * p.va.x + p.va.z * p.va.z);
    }
    if (g_pVirtualMachine->StackPushFloat(d) == 0)
        return -638;
    delete a;
    delete b;
    return 0;
}

// From src/Scripting/0x00658310_ScriptCommand_SETEVENTCREATOR.cpp
// FUNCTION: 0x00658310
int ScriptCommand::SETEVENTCREATOR(int, int)
{
    EngineStructure* obj;
    int value;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&value) == 0)
        return -639;
    if (obj != 0)
        obj->unk24 = value;
    if (g_pVirtualMachine->StackPushEngineStructure(0, obj) == 0)
        return -638;
    if (obj != 0)
        obj->Release(1);
    return 0;
}

// From src/Scripting/0x006585F0_ScriptCommand_SETEVENTLOCATION.cpp
// FUNCTION: 0x006585F0
int ScriptCommand::SETEVENTLOCATION(int, int)
{
    CDataArrays* arr;
    StubBase* pos = 0;
    int idx;
    Vec4f vec;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&arr) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&pos) == 0)
        return -639;
    vec.x = ((Vec4f*)pos)->x;
    vec.y = ((Vec4f*)pos)->y;
    vec.z = ((Vec4f*)pos)->z;
    arr->SetVector(idx, &vec);
    if (g_pVirtualMachine->StackPushEngineStructure(0, arr) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    if (pos != 0) {
        StubBase* p = pos;
        p->NoOp();
        operator delete(p);
    }
    return 0;
}
