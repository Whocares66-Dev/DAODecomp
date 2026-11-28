#include "EC/Cutscene/Actor/ActionJumpToCamera.h"

extern unsigned short DAT_00adef14;

// From
// src/Conversation/0x007DC450_EC_Cutscene_Actor_ActionJumpToCamera_ActionJumpToCamera.cpp
// FUNCTION: 0x007DC450
EC::Cutscene::Actor::ActionJumpToCamera::ActionJumpToCamera(void *reader, void *actor)
    : EC::Cutscene::Actor::Action((Gff4::StructReader *)reader, (EC::Cutscene::Actor *)actor)
{
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    orientation.x = 0.0f;
    orientation.y = 0.0f;
    orientation.z = 0.0f;
    orientation.w = 1.0f;
    actor = &DAT_00adef14;
    Gff4::StructReader *r = (Gff4::StructReader *)reader;
    Gff4::TemplateView buf;
    void *fld = ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(1);
    wchar_t *s = (wchar_t *)r->ReadStringPtr(fld, &actor);
    name.Assign(s);
    *(unsigned char *)&actor = 0;
    fld = ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(0x15c2);
    unsigned char b = r->ReadByte(fld, (unsigned char *)&actor);
    flag44 = b != 0;
    *(unsigned char *)&actor = 0;
    fld = ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(0x15c3);
    b = r->ReadByte(fld, (unsigned char *)&actor);
    flag45 = b != 0;
    fov = 60.0f;
    flag46 = 0;
}

// FUNCTION: 0x007DD050 EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera
void EmitActionJumpToCameraDestructor(EC::Cutscene::Actor::ActionJumpToCamera *action)
{
    action->EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera();
}

// FUNCTION: 0x007DE060
void EC::Cutscene::Actor::ActionJumpToCamera::ApplyLookAtHeight(ECBase::ECString &primaryPlace,
                                                                ECBase::ECDynArray<ECBase::ECString> &secondaryPlaces,
                                                                int *lookingAtType)
{
    float total = 0.0f;
    unsigned int count = 0;
    Actor *primaryActor = actor->player->FindActorJumpedToPlaceAt(primaryPlace, start);
    if (primaryActor != 0)
    {
        total = (float)((double)this->GetGroundDelta(&primaryPlace) + 0.0);
        if (*lookingAtType == 1)
        {
            total = (float)((double)primaryActor->GetHeight() - 1.75 + total);
        }
        count = 1;
    }
    for (unsigned i = 0; i < secondaryPlaces.size(); ++i)
    {
        ActionJumpToCamera *action = this;
        Actor *found = action->actor->player->FindActorJumpedToPlaceAt(secondaryPlaces[i], action->start);
        if (found != 0)
        {
            total = action->GetGroundDelta(&secondaryPlaces[i]) + total;
            if (*lookingAtType == 1)
            {
                total = (float)((double)found->GetHeight() - 1.75 + total);
            }
            count = count + 1;
        }
    }
    float avg = total;
    if (count > 0)
    {
        avg = total / (float)(unsigned int)count;
    }
    __m128 current = *(__m128 *)&position;
    __declspec(align(16)) Math::Vector4f delta;
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = avg;
    *(__m128 *)&position = _mm_add_ps(current, *(__m128 *)&delta);
}
