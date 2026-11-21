#include "../../include/AttackRecord.h"

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

// From src/Game/0x006A0480_AttackRecord_GetTarget.cpp
// FUNCTION: 0x006A0480
void* __stdcall AttackRecord::GetTarget(void* record)
{
    if (record == 0)
        return 0;
    unsigned int id = ((AttackRecord*)record)->targetId;
    record = (void*)id;
    return g_clientExoApp->GetObjectById((unsigned int)record);
}
