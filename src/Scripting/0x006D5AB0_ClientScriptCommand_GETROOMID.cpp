#include <windows.h>
#include <xmmintrin.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class CCArea {
public:
    int GetRoomIdAt(void* point);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
    CCArea* GetAreaById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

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
    int GETROOMID(int commandId, int argumentCount);
};

// FUNCTION: 0x006D5AB0
int ClientScriptCommand::GETROOMID(int commandId, int argumentCount)
{
    Vec4 pos;
    unsigned int id;
    int value = -1;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return -0x27f;
    int obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        *(__m128*)&pos = *(__m128*)(obj + 0x120);
        CCArea* area = g_clientExoApp->GetAreaById(id);
        if (area != 0)
            value = area->GetRoomIdAt(&pos);
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
