#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <xmmintrin.h>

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



// FUNCTION: 0x006D5AB0
int ClientScriptCommand::GETROOMID(int commandId, int argumentCount)
{
    Vec4 pos;
    int id;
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
