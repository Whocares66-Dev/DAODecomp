// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxTagLoaders.h"

// FUNCTION: 0x009100C0 GASExecuteTag::ExecuteWithPriority

// FUNCTION: 0x009100D0 GASExecuteTag::GetPlaceObject2_DepthId

// FUNCTION: 0x009102D0 GASExecuteTag::`scalar deleting destructor'

// FUNCTION: 0x00911B20
void GSTDCALL GFx_RemoveObject2Loader(GFxLoadProcess *p, const GFxTagInfo &tagInfo)
{
    GFxRemoveObject2 *t = p->AllocTag<GFxRemoveObject2>();
    t->Read(p, tagInfo.TagType);
    p->LogParse("  RemoveObject2(%d)\n", t->Depth);
    p->AddExecuteTag(t);
}

// The old RemoveObject tag also names the character; RemoveObject2 has only the depth.
// FUNCTION: 0x0094DAD0
void GFxRemoveObject2::Read(GFxLoadProcess *p, GFxTagType tagType)
{
    if (tagType == GFxTag_RemoveObject)
        Id = GFxResourceId(p->ReadU16());
    Depth = p->ReadU16();
}

// FUNCTION: 0x0094DB70
void GFxRemoveObject2::Execute(GFxSprite *m)
{
    m->RemoveDisplayObject(Depth, Id);
}

// FUNCTION: 0x0094EE90
void GFxRemoveObject2::ExecuteStateReverse(GFxSprite *m, int frame)
{
    GFxCharPosInfo pos;
    UInt frameVar = frame;
    GFxPlaceObject2 *ptag = m->FindPreviousPlaceObjectInfo(&pos, &frameVar, Depth, Id, 0);
    if (ptag)
        ptag->ExecuteWithPos(pos, m, frameVar);
}
