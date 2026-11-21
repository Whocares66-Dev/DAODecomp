#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wstring& other);
    ~wstring();
    unsigned int find(wchar_t c, unsigned int off);
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
class ECString {
public:
    wchar_t pad[14];
    std::wstring Left(int count);
};
}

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
    int StackPopResource(std::wstring* value);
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

// FUNCTION: 0x00658AA0
int ScriptCommand::SETEVENTSCRIPT(int, int)
{
    std::wstring resource;
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return -639;
    std::wstring script(resource);
    script = ((ECBase::ECString*)&script)->Left(script.find(L'.', 0));
    GameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            char* p = obj->vf18();
            ((std::wstring*)(p + 0x26c))->operator=(script);
            p[0x288] = 1;
        } else {
            if (obj->kind == 4) {
                char* p = obj->vf08();
                ((std::wstring*)(p + 0x38c))->operator=(script);
            } else if (obj->kind == 3) {
                char* p = obj->vf1C();
                ((std::wstring*)(p + 0x1f8))->operator=(script);
            }
        }
    }
    return 0;
}
