#include "ScriptArray.h"  // verified class header (tools/adopt.py)

namespace std {
template<> class vector<int> {
public:
    vector(unsigned int count);
    void __declspec(nothrow) _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
class wstring {
public:
    wstring();
    ~wstring();
    char pad0[20];
    int size;
    char pad1[4];
};
}

class CCAreaOfEffectObject {
public:
    int GetCreaturesInside(std::vector<int>* out);
};

class CCModule {
public:
    void GetObjectsInAreaByTag(std::wstring* tag, void* area, std::vector<int>* out);
};

class CClientExoApp {
public:
    void* GetAreaById(unsigned int id);
    CCAreaOfEffectObject* GetAreaOfEffectObjectById(unsigned int id);
    CCModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopString(std::wstring* out);
    int StackPushArray(ScriptArray* param);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int GETOBJECTSINAREA(int commandId, int argumentCount);
};

// FUNCTION: 0x006DB040
int ClientScriptCommand::GETOBJECTSINAREA(int commandId, int argumentCount)
{
    unsigned int areaId;
    if (g_VirtualMachine->StackPopObject(&areaId) == 0)
        return -0x27f;
    std::vector<int>* target = 0;
    std::vector<int> objects(0);
    if (commandId == 0xa2) {
        std::wstring tag;
        if (argumentCount > 1 && g_VirtualMachine->StackPopString(&tag) == 0)
            return -0x27f;
        void* area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0) {
            if (tag.size == 0)
                target = (std::vector<int>*)((char*)area + 0x690);
            else
                g_clientExoApp->GetModule()->GetObjectsInAreaByTag(&tag, area, &objects);
        }
    } else {
        CCAreaOfEffectObject* aoe = g_clientExoApp->GetAreaOfEffectObjectById(areaId);
        if (aoe != 0)
            aoe->GetCreaturesInside(&objects);
    }
    if (target == 0)
        target = &objects;
    ScriptArray* arr = new ScriptArray(target);
    if (g_VirtualMachine->StackPushArray(arr) == 0)
        return -0x27e;
    delete arr;
    return 0;
}
