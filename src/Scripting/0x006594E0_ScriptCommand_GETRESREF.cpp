#include <windows.h>
#include "ResRef.h"
#include "CGameObject.h"

namespace std {
class wstring {
public:
    int pad[6];
    wstring();
    wstring(const char* text);
    ~wstring();
    void operator=(const wstring& other);
};
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* id);
    int StackPushString(std::wstring* s);
};

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETRESREF(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006594E0
int ScriptCommand::GETRESREF(int, int)
{
    #pragma pack(push, 1)
    struct { char pad[7]; char rr[sizeof(ResRef)]; std::wstring result; } ctx;
    #pragma pack(pop)
    unsigned int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            ctx.result = *(std::wstring*)(obj->vf18() + 0x1cc);
        }
        else {
            if (obj->objectType == 4) {
                char* p = (char*)obj->vf08() + 0x18;
                *(ResRef*)ctx.rr = *(ResRef*)(p + 0x68);
                std::wstring tmp(((ResRef*)ctx.rr)->GetBuffer());
                ctx.result = tmp;
            }
            else if (obj->objectType == 3) {
                char* p = (char*)obj->vf1C() + 0x18;
                *(ResRef*)ctx.rr = *(ResRef*)(p + 0x68);
                std::wstring tmp(((ResRef*)ctx.rr)->GetBuffer());
                ctx.result = tmp;
            }
        }
    }
    if (g_pVirtualMachine->StackPushString(&ctx.result) == 0)
        return -638;
    return 0;
}
