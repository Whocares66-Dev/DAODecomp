#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;


// keeps its own CCPlaceable: C2621 member 'CCPlaceable::effects' of union 'CCPlaceable::<unnamed-tag>' has copy constructor
class CCPlaceable {
public:
    char pad0[0x70];
    // Storage view: SEffectsHolder is abstract; its subobject starts at 0x70.
    char effects[sizeof(SEffectsHolder)];
    char pad1[0x638 - 0x70 - sizeof(SEffectsHolder)];
    unsigned char baseType;
    bool DoorBlocks();
    void SetCollisionBlocking(bool blocking);
    void UpdateDoorCollision(bool param_1);
};

// FUNCTION: 0x0074E850
void CCPlaceable::UpdateDoorCollision(bool param_1)
{
    static float s_doorOpenModelValue;
    if (baseType == 1) {
        bool blocks = DoorBlocks();
        SetCollisionBlocking(blocks);
        int mode = g_clientExoApp->GetGameMode();
        if (!blocks && (param_1 || (mode != 4 && mode != 5))) {
            reinterpret_cast<SEffectsHolder*>(effects)->SetFadeScale(s_doorOpenModelValue);
            return;
        }
        reinterpret_cast<SEffectsHolder*>(effects)->SetFadeScale(1.0f);
    }
}
