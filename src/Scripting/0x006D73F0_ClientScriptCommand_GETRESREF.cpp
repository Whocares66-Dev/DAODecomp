#include <windows.h>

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

class ResRef {
public:
    unsigned char raw[65];
    char* GetBuffer();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* id);
    int StackPushString(std::wstring* s);
};

class CGameObject;
class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(int);
    virtual char* vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    virtual char* vf1C();
    int pad[4];
    unsigned char objectType;
};

class ClientScriptCommand {
public:
    int GETRESREF(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006D73F0
int ClientScriptCommand::GETRESREF(int, int)
{
    #pragma pack(push, 1)
    struct { char pad[7]; ResRef rr; std::wstring result; } ctx;
    #pragma pack(pop)
    unsigned int objId;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            ctx.result = *(std::wstring*)(obj->vf18() + 0x1cc);
        }
        else {
            if (obj->objectType == 4) {
                char* p = obj->vf08() + 0x18;
                ctx.rr = *(ResRef*)(p + 0x68);
                std::wstring tmp(ctx.rr.GetBuffer());
                ctx.result = tmp;
            }
            else if (obj->objectType == 3) {
                char* p = obj->vf1C() + 0x18;
                ctx.rr = *(ResRef*)(p + 0x68);
                std::wstring tmp(ctx.rr.GetBuffer());
                ctx.result = tmp;
            }
        }
    }
    if (g_VirtualMachine->StackPushString(&ctx.result) == 0)
        return -638;
    return 0;
}






