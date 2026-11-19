#include <windows.h>
#include <xmmintrin.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* id);
    int StackPopEngineStructure(int a, int* out);
};

class Stub {
public:
    int value;
    void NoOp();
};

class ECMemory {
public:
    static void Free(void* p);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void SetLocation(unsigned int area, void* pos, bool b);
    int pad0[0x94];
    unsigned int areaId;
    void SetPosition(void* position, bool force);
    void SetOrientation(const __m128* v);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
    unsigned int GetAreaById(unsigned int id);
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
    int unk0;
    int mode;
};

__declspec(align(16)) struct Vec3 {
    float x;
    float y;
    float z;
};

// FUNCTION: 0x0065B3B0
int ScriptCommand::SETLOCATION(int, int)
{
    unsigned int objId;
    Stub* p = 0;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (int*)&p) == 0)
        return -639;
    CCObject* obj = (CCObject*)g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        Vec3 v;
        if (obj->areaId != (unsigned int)p[8].value)
        {
            unsigned int area = g_clientExoApp->GetAreaById(p[8].value);
            if (area != 0)
            {
                v.x = ((float*)p)[0];
                v.y = ((float*)p)[1];
                v.z = ((float*)p)[2];
                obj->SetLocation(area, &v, false);
            }
        }
        v.x = ((float*)p)[0];
        v.y = ((float*)p)[1];
        v.z = ((float*)p)[2];
        obj->SetPosition(&v, false);
        v.x = ((float*)p)[4];
        v.y = ((float*)p)[5];
        v.z = ((float*)p)[6];
        obj->SetOrientation((const __m128*)&v);
    }
    if (p != 0)
    {
        Stub* q = p;
        q->NoOp();
        ECMemory::Free(q);
    }
    return 0;
}
