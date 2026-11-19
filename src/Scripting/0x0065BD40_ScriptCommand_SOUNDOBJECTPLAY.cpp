#include <windows.h>

class CCSoundObject {
public:
    void Play();
};

class CObject {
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
    virtual CCSoundObject* GetSoundObject();
};

class CClientExoApp {
public:
    CObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SOUNDOBJECTPLAY(int, int);
};

// FUNCTION: 0x0065BD40
int ScriptCommand::SOUNDOBJECTPLAY(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        CCSoundObject* snd = obj->GetSoundObject();
        if (snd != 0)
            snd->Play();
    }
    return 0;
}
