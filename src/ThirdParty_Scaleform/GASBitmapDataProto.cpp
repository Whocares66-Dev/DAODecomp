// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxSoundObject.h"

extern const GASNameFunction g_gasBitmapDataFunctionTable[];

// FUNCTION: 0x009A5C50
GASBitmapDataProto::GASBitmapDataProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASBitmapData>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasBitmapDataFunctionTable, prototype);
}

// FUNCTION: 0x009B9590 GASPrototype<GASBitmapData>::GetMemberRaw

// FUNCTION: 0x009A54E0 GASPrototype<GASBitmapData,GASEnvironment>::DoesImplement

const GASNameFunction g_gasBitmapDataFunctionTable[] = {{"loadBitmap", &GASSoundProto::GetTransform}, {0, 0}};
