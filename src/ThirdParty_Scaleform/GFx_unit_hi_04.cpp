// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxArray.h"
#include "gfx/GFxBitmapData.h"
#include "gfx/Text/GFxStyleSheet.h"

// Initializes an interface and assigns its width and height properties.
// From src/ThirdParty_Scaleform/0x009A4F00_FUN_009A4F00.cpp
// FUNCTION: 0x009A4F00
void GASBitmapData::commonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_BitmapData));
    SetMemberRaw(penv->GetSC(), penv->GetGC()->GetStringManager()->CreateConstString("width"),
                 GASValue(GASValue::UNSET), GASPropFlags(GASPropFlags::PropFlag_ReadOnly));
    SetMemberRaw(penv->GetSC(), penv->GetGC()->GetStringManager()->CreateConstString("height"),
                 GASValue(GASValue::UNSET), GASPropFlags(GASPropFlags::PropFlag_ReadOnly));
}

// Compares two values and releases their string data.
// From src/ThirdParty_Scaleform/0x009A9B10_FUN_009A9B10.cpp
// FUNCTION: 0x009A9B10
bool operator==(GFxTextStyleKey a, GFxTextStyleKey b)
{
    return a.Type == b.Type && a.Value == b.Value;
}

// Sorts a nonempty array with a copy of the supplied comparison context.
// From src/ThirdParty_Scaleform/0x009B7E90_FUN_009B7E90.cpp
// FUNCTION: 0x009B7E90
template <> inline __declspec(noinline) void GASArrayObject::Sort<GASArraySortFunctor>(GASArraySortFunctor &sf)
{
    if (Elements.size() > 0)
    {
        GArrayAdaptor<GASValue *> a(&Elements[0], (UInt)Elements.size());
        GAlg::QuickSort(a, sf);
    }
}

extern void (GASArrayObject::*const EmitGASArrayObject_SortFunctor)(GASArraySortFunctor &) =
    &GASArrayObject::Sort<GASArraySortFunctor>;
