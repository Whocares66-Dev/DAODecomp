#include "Resources.h"  // verified class header (tools/adopt.py)
extern int DAT_00AF046C;

class ScriptDebugger {
public:
    int LoadResource(void* name, void* outData, void* outSize, void* owner);
};

// FUNCTION: 0x00A3E1B0
int ScriptDebugger::LoadResource(void* name, void* outData, void* outSize, void* owner)
{
    const wchar_t* s;
    if (*(unsigned*)((char*)name + 0x18) >= 8) {
        s = *(const wchar_t**)((char*)name + 4);
    } else {
        s = (const wchar_t*)((char*)name + 4);
    }
    ECBase::ECString local2c(s);
    if (owner != 0) {
        local2c.append(*(const ECBase::ECString*)((char*)owner + 0x20));
    }
    *(Resources*)this = Resources::Find(&local2c, DAT_00AF046C);
    if (*(int*)this == 0) {
        return -603;
    }
    *(void**)outData = ((Resources*)this)->Data();
    *(int*)outSize = ((Resources*)this)->Size();
    return 0;
}
