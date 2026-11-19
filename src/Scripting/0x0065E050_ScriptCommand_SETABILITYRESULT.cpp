#include <windows.h>
#include <xmmintrin.h>
#undef GetObject  // windows.h maps GetObject to GetObjectA (GDI); the game's method is GetObject

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CDataArrays {
public:
    int GetInteger(unsigned int index);
    int GetObject(unsigned int index);
    float* GetVector(unsigned int index);
};

class CCObject {
public:
    int GetCurrentCommand();
};

class CCCreature {
public:
    int* GetCastRecord();
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

struct CCommandRec {
    int unk0;
    CDataArrays* data;
};

__declspec(align(16)) struct Vec4Out {
    float x;
    float y;
    float z;
    float w;
};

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
    int unk0;
    int mode;
};

// FUNCTION: 0x0065E050
int ScriptCommand::SETABILITYRESULT(int, int argc)
{
    int objId = -1;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int a = -1;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    int b = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCObject* obj = (CCObject*)g_clientExoApp->GetCreatureById(objId);
    if (obj == 0)
        return 1;
    CCommandRec* cmd = (CCommandRec*)obj->GetCurrentCommand();
    if (cmd == 0)
        return 1;
    {
        {
            int v0 = cmd->data->GetInteger(0);
            int o1 = cmd->data->GetObject(1);
            int o0 = cmd->data->GetObject(0);
            float* vec = cmd->data->GetVector(0);
            Vec4Out tmp;
            tmp.x = vec[0];
            tmp.y = vec[1];
            tmp.z = vec[2];
            int* p = ((CCCreature*)obj)->GetCastRecord();
            if (p != 0)
            {
                p[1] = o0;
                p[0] = v0;
                p[2] = a;
                *(__m128*)(p + 4) = *(__m128*)&tmp;
                p[0xf] = o1;
                p[0x10] = b;
            }
            return 0;
        }
    }
}
