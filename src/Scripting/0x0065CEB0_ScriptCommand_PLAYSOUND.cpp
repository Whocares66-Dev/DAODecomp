#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class SoundManager {
public:
    static void* Get();
    void PlayOneShot(ECBase::ECString* name, Vec4* pos, bool loop, unsigned int* extra);
};



class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int PLAYSOUND(int, int);
};

// FUNCTION: 0x0065CEB0
int ScriptCommand::PLAYSOUND(int, int)
{
    ECBase::ECString name;
    int id;
    Vec4 pos;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    int* obj = (int*)g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        pos.x = *(float*)((char*)obj + 0x120);
        pos.y = *(float*)((char*)obj + 0x124);
        pos.z = *(float*)((char*)obj + 0x128);
        ((SoundManager*)SoundManager::Get())->PlayOneShot(&name, &pos, false, 0);
    }
    return 0;
}
