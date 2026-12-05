// The original translation unit of the object 0x00A64620..0x00A64640 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ILodRecycler.h"
#include "EffectsHolder.h"
#include "Gff4/BlockRef.h"

ILodRecycler *ILodRecycler::s_instance;

// From src/Rendering/0x00A64620_ILodRecycler_ILodRecycler.cpp
// FUNCTION: 0x00A64620
ILodRecycler::ILodRecycler()
{
    s_instance = this;
}

// From src/Game/0x00A64630_EffectsHolder_HasEffectListField.cpp
// FUNCTION: 0x00A64630
bool EffectsHolder::HasEffectListField(void *saveStruct)
{
    return ((Gff4::BlockRef *)saveStruct)->HasField(0x40ef);
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
EffectList *EffectsHolder::vf04()
{
    return 0;
}
