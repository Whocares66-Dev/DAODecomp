#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#include <windows.h>
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "PlayerSteering.h"  // verified class header (tools/adopt.py)

class CCParty;

class CVirtualMachine {
public:
    int StackPopVector(float* v);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
    int GetControlledCreatureId();
};

extern CVirtualMachine* g_VirtualMachine;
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
    int PERFORMWALKTO(int id, int nArgs);
};

// FUNCTION: 0x006D3C70
int ClientScriptCommand::PERFORMWALKTO(int id, int nArgs)
{
    Math::Vector4f pos;
    float zero = 0.0f;
    pos.x = zero;
    pos.y = zero;
    pos.z = zero;
    if (g_VirtualMachine->StackPopVector((float*)&pos) == 0)
        return -0x27f;
    if (g_clientExoApp->GetParty() != 0) {
        int cid;
        if (g_clientExoApp == 0)
            cid = -1;
        else
            cid = g_clientExoApp->GetControlledCreatureId();
        int creature = g_clientExoApp->GetCreatureById(cid);
        if (creature != 0) {
            PlayerSteering* steer = *(PlayerSteering**)(creature + 0x764);
            if (steer != 0)
                steer->MoveToPoint(&pos, -1);
        }
    }
    return 0;
}
