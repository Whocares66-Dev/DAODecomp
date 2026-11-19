#include <windows.h>

namespace std {
template<class T> class set {
public:
    bool Contains(const T* key);
};
}

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientExoApp {
public:
    char* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int ISPERCEIVING(int commandId, int argumentCount);
};

// FUNCTION: 0x006DA160
int ClientScriptCommand::ISPERCEIVING(int commandId, int argumentCount)
{
    unsigned int creatureId;
    unsigned int key;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&key) == 0)
        return -0x27f;
    char* creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0) {
        unsigned int k = key;
        value = ((std::set<unsigned int>*)(creature + 0xc18))->Contains(&k);
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
