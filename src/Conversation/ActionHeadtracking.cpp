#include "EC/Cutscene/Actor/ActionHeadtracking.h"
#include "Gff4/StructReader.h"

namespace EC
{
namespace Cutscene
{
__declspec(align(16)) struct PosBuf
{
    union {
        struct
        {
            float x;
            float y;
        } v;
        double d;
    };
    float z;
};
} // namespace Cutscene
} // namespace EC

namespace EC
{
namespace Cutscene
{
union Slot {
    float f;
    unsigned int u;
    bool b;
};
} // namespace Cutscene
} // namespace EC

// From
// src/Conversation/0x007CD310_EC_Cutscene_Actor_ActionHeadtracking_WantsSubsteps.cpp
// FUNCTION: 0x007CD310
int EC::Cutscene::Actor::ActionHeadtracking::WantsSubsteps()
{
    CutscenePlayer *pCVar1 = actor->player;
    if (pCVar1->seekMode != 0)
    {
        if (pCVar1->periodicRealignment == 0)
        {
            return false;
        }
    }
    return true;
}

// From
// src/Conversation/0x007CD340_EC_Cutscene_Actor_ActionHeadtracking_Reset.cpp
// FUNCTION: 0x007CD340
void EC::Cutscene::Actor::ActionHeadtracking::Reset()
{
    unk34 = 0.0f;
}

// From
// src/Conversation/0x007D0D00_EC_Cutscene_Actor_ActionHeadtracking_Update.cpp
// FUNCTION: 0x007D0D00
void EC::Cutscene::Actor::ActionHeadtracking::Update(float dt, float tLocal)
{
    LookAt *lookAt = actor->GetLookAt();
    if (lookAt == 0)
    {
        return;
    }
    Actor *other = actor->player->FindActorById(field_0x28);
    if (other == actor)
    {
        other = 0;
    }
    EC::Cutscene::Slot slot;
    EC::Cutscene::PosBuf buf;
    slot.b = false;
    if (firstFrame)
    {
        lookAt->Enable();
        lookAt->SetTurnSpeedMultiplier(field_0x2C);
        if (other == 0)
        {
            lookAt->SetNeutralOffset(0.0f, 0.0f);
            lookAt->SetTargetPosition(0, 0);
        }
        if (field_0x30)
        {
            actor->realignWanted = 1;
            actor->realignSkipsToleranceTest = 1;
            actor->realignForced = 1;
            buf.v.x = start + tLocal;
            actor->RealignOrientation(buf.v.x);
        }
    }
    if (other != 0)
    {
        if (tLocal >= other->unk164 && other->player->periodicRealignment != 0)
        {
            slot.b = true;
            other->unk164 = other->unk164 + 1.0;
        }
        buf.v.x = 0.0f;
        buf.v.y = 0.0f;
        buf.z = 0.0f;
        other->GetModelPlacement(&buf.v.x, 0, 0, slot.b);
        lookAt->SetTargetPosition(1, &buf);
    }
    else
    {
        lookAt->SetTargetPosition(0, 0);
    }
    slot.f = 1.0f / actor->player->fps;
    buf.d = tLocal;
    while (slot.f + field_0x34 <= buf.d)
    {
        CutscenePlayer *p = actor->player;
        if (p->seekMode != 0 && p->periodicRealignment == 0)
        {
            slot.f = tLocal - field_0x34;
        }
        field_0x34 = field_0x34 + slot.f;
        lookAt->Apply(slot.f, false);
        actor->movedThisStep = 1;
    }
}

// From
// src/Conversation/0x007DA820_EC_Cutscene_Actor_ActionHeadtracking_ActionHeadtracking.cpp
// FUNCTION: 0x007DA820
EC::Cutscene::Actor::ActionHeadtracking::ActionHeadtracking(Gff4::StructReader *reader, void *actor)
    : EC::Cutscene::Actor::Action(reader, static_cast<Actor *>(actor))
{
    Gff4::TemplateView buf;
    union {
        float f;
        unsigned int u;
        unsigned char c;
    } slot;
    slot.f = 1.0f;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15f5);
    this->field_0x2C = reader->ReadFloat(field, &slot.f);
    slot.u = 0xffffffff;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15f4);
    this->field_0x28 = reader->ReadDword(field, &slot.u);
    slot.c = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15fc);
    unsigned char b0 = reader->ReadByte(field, &slot.c);
    this->field_0x30 = b0 != 0;
    slot.c = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x15fd);
    unsigned char b1 = reader->ReadByte(field, &slot.c);
    this->field_0x34 = 0.0f;
    this->field_0x31 = b1 != 0;
}
