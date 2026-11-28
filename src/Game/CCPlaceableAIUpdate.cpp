// CCPlaceable's per-frame update (SetRoomSeenState stays with it: AIUpdate
// matches only where its body is visible). Kept apart from CCPlaceable.cpp: AIUpdate calls
// CCObject::GetModelObject (0x006958D0) directly, while CCPlaceable's vftable,
// emitted there by the constructor, holds the jump thunk 0x0069A100 in that slot.
#include "CCPlaceable.h"
#include "CCArea.h"
#include "IRoomLayout.h"
#include "Graphics/IBaseObject.h"

namespace Math
{
bool __cdecl IsWithinTolerance(float a, float b, float tol);
}

// FUNCTION: 0x0074BDE0
void CCPlaceable::SetRoomSeenState(int *state)
{
    if (roomSeenState != *state)
    {
        roomSeenState = *state;
        UpdateGlow();
    }
}

static __forceinline IRoomLayout *GetLayout(CCArea &area, int id)
{
    return static_cast<IRoomLayout *>(area.GetRoomById(id));
}

// FUNCTION: 0x0074D8C0
void CCPlaceable::AIUpdate(float dt)
{
    DispatchAnimationEvents(false);
    int seen = 0;
    CCArea *area = Area();
    if (area != 0)
    {
        if (usesOwnRoom != 0)
        {
            IRoomLayout *ownRoom = GetLayout(*area, roomId);
            if (ownRoom != 0)
            {
                float darkness = ownRoom->GetDarknessLevel();
                if (!Math::IsWithinTolerance(darkness, roomDarkness, 0.000001f))
                {
                    roomDarkness = darkness;
                    Graphics::IBaseObject *model = (Graphics::IBaseObject *)CCObject::GetModelObject();
                    if (model != 0)
                        model->SetTintAlpha(&roomDarkness);
                }
                seen = ownRoom->seenState;
            }
        }
        else
        {
            int firstState = 0;
            int secondState = 0;
            if (roomId1 != -1)
            {
                IRoomLayout *linkedRoom = GetLayout(*area, roomId1);
                if (linkedRoom != 0)
                    firstState = linkedRoom->seenState;
            }
            if (roomId2 != -1)
            {
                IRoomLayout *linkedRoom = GetLayout(*area, roomId2);
                if (linkedRoom != 0)
                    secondState = linkedRoom->seenState;
            }
            if (firstState == 1 || secondState == 1)
                seen = 1;
            else if (firstState == 2 || secondState == 2)
                seen = 2;
        }
    }
    collisionEventRaised = 0;
    if (seen == 0 || (room == 0 && usesOwnRoom != 0))
    {
        SetShownInRoom(0);
    }
    else
    {
        SetShownInRoom(1);
        ApplyFade(false);
    }
    SetRoomSeenState(&seen);
    UpdateTurn(dt);
}
