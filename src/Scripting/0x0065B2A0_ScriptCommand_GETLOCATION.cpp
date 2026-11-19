#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

class CScriptLocation {
public:
    CScriptLocation();
    ~CScriptLocation();
    Vec4f a;
    Vec4f b;
    int c;
};

class CGameObject {
public:
    char pad0[0x120];
    Vec4f a;
    Vec4f b;
    char pad1[0x254 - 0x140];
    int c;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushEngineStructure(int, void*);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065B2A0
int ScriptCommand::GETLOCATION(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CScriptLocation* loc = new CScriptLocation();
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        loc->c = obj->c;
        *(__m128*)&loc->a = *(__m128*)&obj->a;
        *(__m128*)&loc->b = *(__m128*)&obj->b;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, loc) == 0)
        return -638;
    delete loc;
    return 0;
}
