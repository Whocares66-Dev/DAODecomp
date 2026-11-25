#include "Stub.h"

#include "CGameEffect.h"

// FUNCTION: 0x0065C760
void __stdcall CGameEffect::Prepare(CGameEffect* self, int type, float f, int creatorId, int ability)
{
    if (type > 0 && (type <= 4 || type == 6))
        self->durationType = (unsigned char)type;
    else
        self->durationType = 3;
    if (type == 2) {
        int r = (int)((double)f * 1000.0);
        if (r == 0)
            Stub::ReturnFalse();
        self->duration = r;
    }
    SetCreatorFromObjectId(self, creatorId);
    self->abilityId = ability;
}
