#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class SoundManager {
public:
    static void* Get();
    void PlayOneShot(std::wstring* name, Vec4* pos, bool loop, unsigned int* extra);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopString(std::wstring* out);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int PLAYSOUND(int, int);
};

// FUNCTION: 0x0065CEB0
int ScriptCommand::PLAYSOUND(int, int)
{
    std::wstring name;
    unsigned int id;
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
