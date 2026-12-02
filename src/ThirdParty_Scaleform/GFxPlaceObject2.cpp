// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x0094DAB0
GASExecuteTag::DepthResId GFxPlaceObject2::GetPlaceObject2_DepthId() const
{
    return DepthResId(GFxResourceId(), Pos.Depth);
}

// FUNCTION: 0x0094ECC0
void GFxPlaceObject2::ExecuteStateReverse(GFxSprite *m, int frame)
{
    switch (PlaceType)
    {
    case Place_Add:
        m->RemoveDisplayObject(Pos.Depth, (TagType == GFxTag_PlaceObject) ? Pos.CharacterId : GFxResourceId());
        break;

    case Place_Move: {
        GFxCharPosInfo pos;
        UInt frameVar = frame;
        UInt flags = GFxSprite::FindPrev_AllowMove;
        if (Pos.HasCxform)
            flags |= GFxSprite::FindPrev_NeedCXForm;
        if (Pos.HasMatrix)
            flags |= GFxSprite::FindPrev_NeedMatrix;
        if (Pos.BlendMode)
            flags |= GFxSprite::FindPrev_NeedBlend;
        if (Pos.TextFilter)
            flags |= GFxSprite::FindPrev_NeedFilters;
        if (m->FindPreviousPlaceObjectInfo(&pos, &frameVar, Pos.Depth, GFxResourceId(), flags))
            ExecuteWithPos(pos, m);
    }
    break;

    case Place_Replace: {
        GFxCharPosInfo pos;
        UInt frameVar = frame;
        UInt flags = 0;
        if (Pos.HasCxform)
            flags |= GFxSprite::FindPrev_NeedCXForm;
        if (Pos.HasMatrix)
            flags |= GFxSprite::FindPrev_NeedMatrix;
        if (Pos.BlendMode)
            flags |= GFxSprite::FindPrev_NeedBlend;
        if (Pos.TextFilter)
            flags |= GFxSprite::FindPrev_NeedFilters;
        GFxPlaceObject2 *ptag = m->FindPreviousPlaceObjectInfo(&pos, &frameVar, Pos.Depth, GFxResourceId(), flags);
        if (ptag)
            ptag->ExecuteWithPos(pos, m, frameVar);
    }
    break;
    }
}

// FUNCTION: 0x00956200
GFxPlaceObject2::GFxPlaceObject2()
{
    TagType = GFxTag_End;
    Name = 0;
    PlaceType = Place_Add;
}

// FUNCTION: 0x00956260 GFxPlaceObject2::Execute

// FUNCTION: 0x00956280
GFxPlaceObject2::~GFxPlaceObject2()
{
    for (UPInt i = 0, n = EventHandlers.size(); i < n; i++)
        delete EventHandlers[i];
    EventHandlers.resize(0);
    if (Name)
        GFREE(Name);
}

// FUNCTION: 0x009575C0 GFxPlaceObject2::`scalar deleting destructor'
