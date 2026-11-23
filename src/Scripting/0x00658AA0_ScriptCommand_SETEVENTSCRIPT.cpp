#pragma strict_gs_check(on)
#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

// Out-of-line standard-library entry points absent from the specialized header.
void FUN_004c1000();
void FUN_004c2ab0();
typedef unsigned (__thiscall *StringFindChar)(const ECBase::ECString*, wchar_t, unsigned);
typedef ECBase::ECString& (__thiscall *StringAssign)(ECBase::ECString*, const ECBase::ECString&);
class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual char* vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual char* vf18();
    virtual char* vf1C();
    unsigned char pad0[0x10];
    unsigned char kind;
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopResource(ECBase::ECString* value);
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETEVENTSCRIPT(int, int);
};

struct ObjectId { int value; ObjectId() {} };

__forceinline int SetEventScript(const ObjectId& id)
{
    ECBase::ECString resource;
    if (g_pVirtualMachine->StackPopObject(&const_cast<ObjectId&>(id).value) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return -639;
    ECBase::ECString script(resource);
    ((StringAssign)FUN_004c2ab0)(&script, script.Left(((StringFindChar)FUN_004c1000)(&script, L'.', 0)));
    GameObject* obj = g_clientExoApp->GetGameObjectById(id.value);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            char* p = obj->vf18();
            ((StringAssign)FUN_004c2ab0)((ECBase::ECString*)(p + 0x26c), script);
            p[0x288] = 1;
        } else {
            if (obj->kind == 4) {
                char* p = obj->vf08();
                ((StringAssign)FUN_004c2ab0)((ECBase::ECString*)(p + 0x38c), script);
            } else if (obj->kind == 3) {
                char* p = obj->vf1C();
                ((StringAssign)FUN_004c2ab0)((ECBase::ECString*)(p + 0x1f8), script);
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00658AA0
int ScriptCommand::SETEVENTSCRIPT(int, int)
{
    return SetEventScript(ObjectId());
}
