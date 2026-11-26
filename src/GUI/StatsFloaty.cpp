#include "StatsFloaty.h"
#include "Floaty.h"  // verified class header (tools/adopt.py)
#include <string.h>

__declspec(noinline) Floaty::Floaty() {}

__declspec(noinline) void Floaty::Init(bool announce, void* obj, unsigned int id)
{
    unk1C = -1.0f;
    unk10 = obj;
    unk14 = id;
    unk18 = false;
    unk20 = false;
    unk21 = false;
    unk22 = false;
    unk24 = 0;
    ClearUnk40();
}


// From src/GUI/0x007645C0_StatsFloaty_StatsFloaty.cpp
// FUNCTION: 0x007645C0
StatsFloaty::StatsFloaty()
{
}

// From src/GUI/0x007645D0_StatsFloaty_IsKind.cpp
// FUNCTION: 0x007645D0
bool StatsFloaty::IsKind(int kind)
{
    return kind == 1;
}

// From src/GUI/0x00764A40_StatsFloaty_Init.cpp
// FUNCTION: 0x00764A40
void StatsFloaty::Init(bool announce, void* obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    memset(&unk50, 0, 16);
    if (announce) {
        QueueCreate(0);
    }
}
