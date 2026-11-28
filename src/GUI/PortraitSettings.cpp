#include "PortraitSettings.h"
#include "Stub.h"

// From src/GUI/0x007B2730_PortraitSettings_CopyFrom.cpp
// FUNCTION: 0x007B2730
void PortraitSettings::CopyFrom(void *source)
{
    PortraitSettings *src = (PortraitSettings *)source;
    typedef void(__thiscall * SetFn)(void *, float);
    void **vt = *(void ***)&unk6C;
    unk58 = src->unk58;
    unk5C = src->unk5C;
    unk60 = src->unk60;
    unk64 = src->unk64;
    unk68 = src->unk68;
    ((SetFn)vt[0x54 / 4])(&unk6C, ((Stub *)&src->unk6C)->GetFloat_0xC());
    unk7C = src->unk7C;
}
