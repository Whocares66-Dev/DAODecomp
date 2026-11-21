#include <windows.h>
#include <new>

namespace std {
template<class T> class vector {
public:
    vector(int count);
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

class ScriptArray {
public:
    ScriptArray(void* objectVector);
    ~ScriptArray();
    int pad[2];
};

class CCAreaOfEffectObject {
public:
    int GetCreaturesInside(std::vector<void*>* out);
};

class CCModule {
public:
    void GetObjectsInAreaByTag(std::wstring* tag, void* area, std::vector<void*>* out);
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
    std::vector<void*>* target = 0;
    std::vector<void*> objects(0);
    if (commandId == 0xa2) {
        std::wstring tag;
        if (argumentCount > 1 && g_VirtualMachine->StackPopString(&tag) == 0)
            return -0x27f;
        void* area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0) {
            if (tag.size == 0)
                target = (std::vector<void*>*)((char*)area + 0x690);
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
