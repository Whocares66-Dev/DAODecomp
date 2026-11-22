#include <windows.h>
#include "DisplayFloatyMessage.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    int unk0;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopString(std::wstring* out);
    int StackPopInteger(int* out);
    int StackPopFloat(float* out);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

bool __cdecl IsObjectNearCameraFocus(CCObject* obj);

namespace Messages {
bool __cdecl Send(void* param_1, void* param_2);
}

class ScriptCommand {
public:
    int DISPLAYFLOATYMESSAGE(int, int);
};

inline void* __cdecl operator new(unsigned int, void* storage) { return storage; }

struct TextStorage {
    char storage[sizeof(std::wstring)];
    TextStorage() { new (storage) std::wstring; }
    ~TextStorage() { get().~wstring(); }
    std::wstring& get() { return *reinterpret_cast<std::wstring*>(storage); }
};

// FUNCTION: 0x00662180
int ScriptCommand::DISPLAYFLOATYMESSAGE(int, int argc)
{
    unsigned int objectId = 0xffffffff;
    TextStorage textStorage;
    std::wstring& text = textStorage.get();
    float duration = 0.0f;
    int style = 0;
    int colour = 0xffffff;
    CCObject* obj;

    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&text) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&style) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&colour) == 0)
        return -639;
    if (argc > 4) {
        if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
            return -639;
    }
    obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        if (IsObjectNearCameraFocus(obj)) {
            Messages::Send(&DisplayFloatyMessage(objectId, text, style, colour, duration), (char*)obj + 0x18);
        }
    }
    return 0;
}





