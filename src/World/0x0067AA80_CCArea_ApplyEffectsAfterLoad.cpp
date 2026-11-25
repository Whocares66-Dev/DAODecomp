#include "SmartData/Attribute.h"
#include <string.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "ResRef.h"  // verified class header (tools/adopt.py)
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)

#pragma pack(push, 1)
#include "ECBase/ECString.h"


struct LocalRes {
    char a;
    char b;
    char c;
    struct { int w[16]; char tail; } ref; // Unconstructed ResRef representation.
};
#pragma pack(pop)



#include "CCArea.h"


// FUNCTION: 0x0067AA80
int CCArea::ApplyEffectsAfterLoad()
{
    LocalRes local;
    memcpy(&local.ref, (char*)this + 0x80, 0x41);
    ECBase::ECString name(((ResRef*)&local.ref)->ToCString());
    ((SEffectsHolder*)((char*)this + 0xCC))->ApplyAllEffects(0);
    ((CGameObject*)this)->vf64();
    return 1;
}
