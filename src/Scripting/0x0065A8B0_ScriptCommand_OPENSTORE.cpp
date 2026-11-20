#include <windows.h>

namespace Messages {
class Message {
public:
    virtual int GetType();
    virtual int Clone();
    virtual int InitType();
    ~Message();
    Message();
};

bool Send(void* param_1, void* param_2);
}

class OpenStoreMessage : public Messages::Message {
public:
    virtual int GetType();
    virtual int Clone();
    virtual int InitType();
    OpenStoreMessage() {}
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CGameObject {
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
    virtual void* vf50();
};

class ScriptCommand {
public:
    int OPENSTORE(int, int);
};

// FUNCTION: 0x0065A8B0
int ScriptCommand::OPENSTORE(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CGameObject* obj = (CGameObject*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        char* store = (char*)obj->vf50();
        if (store != 0) {
            OpenStoreMessage msg;
            Messages::Send(&msg, store + 0x18);
        }
    }
    return 0;
}

