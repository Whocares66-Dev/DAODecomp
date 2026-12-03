// The original translation unit of the object 0x007DCA60..0x007DCD30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "EC/Cutscene/Actor/ActionSetGore.h"
#include "Gff4/StructReader.h"
#include "CAppearance.h"
#include "CCCreature.h"

void SetModelGoreThreshold(void *model, float goreLevel);

struct TemplateBuf
{
    int pad[4];
    ~TemplateBuf()
    {
    }
};

#include "EC/Cutscene/Actor/ActionSetFog.h"

namespace Graphics
{
void SetFogOverride(const void *fog_or_null);

}

namespace Gff4
{
class TemplateRef
{
  public:
    int a, b, c, d;
};

} // namespace Gff4

#include "EC/Cutscene/Actor/ActionSkipMarker.h"
#include <algorithm>
#include <functional>

// From
// src/Conversation/0x007DCA60_EC_Cutscene_Actor_ActionSetGore_ActionSetGore.cpp
// FUNCTION: 0x007DCA60
EC::Cutscene::Actor::ActionSetGore::ActionSetGore(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    TemplateBuf buf;
    float dflt = 0.0f;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&buf))->FindFieldById(0x1676);
    unk28 = reader->ReadFloat(field, &dflt);
}

// From src/Conversation/0x007CE6F0_EC_Cutscene_Actor_ActionSetFog_Update.cpp
#define field_0x30 fog.value
#undef field_0x30

// From
// src/Conversation/0x007DCAF0_EC_Cutscene_Actor_ActionSetFog_ActionSetFog.cpp
// FUNCTION: 0x007DCAF0
EC::Cutscene::Actor::ActionSetFog::ActionSetFog(void *gffStruct, void *actor)
    : Action(static_cast<Gff4::StructReader *>(gffStruct), static_cast<Actor *>(actor))
{
    __declspec(align(16)) struct Local
    {
        Gff4::TemplateRef vec;
        Gff4::TemplateRef ref;
    } local;
    __declspec(align(16)) struct Vec3F
    {
        float x, y, z, w;
    } def;
    float d;
    unsigned char flag;
    Gff4::StructReader *reader = (Gff4::StructReader *)gffStruct;
    flag = 0;
    void *field = reader->GetTemplateView(&local.vec)->FindFieldById(0xc60);
    field_0x28 = reader->ReadByte(field, &flag) != 0;
    def.x = 0.0f;
    def.y = 0.0f;
    def.z = 0.0f;
    reader->ReadFloatVector3(&local.vec, reader->GetTemplateView(&local.ref)->FindFieldById(0x5801), (float *)&def);
    fog.value = *(__m128 *)&local.vec;
    d = 0.0f;
    field = reader->GetTemplateView(&local.ref)->FindFieldById(0x5802);
    field_0x40 = reader->ReadFloat(field, &d);
    d = 0.0f;
    field = reader->GetTemplateView(&local.ref)->FindFieldById(0x5803);
    field_0x44 = reader->ReadFloat(field, &d);
    d = 0.0f;
    field = reader->GetTemplateView(&local.ref)->FindFieldById(0x5804);
    field_0x48 = reader->ReadFloat(field, &d);
}

// From
// src/Conversation/0x007DCC60_EC_Cutscene_Actor_ActionSkipMarker_ActionSkipMarker.cpp
// FUNCTION: 0x007DCC60
EC::Cutscene::Actor::ActionSkipMarker::ActionSkipMarker(void *gffStruct, Actor *actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader *>(gffStruct), actor)
{
    if (actor->player->runTime == 0.0f || actor->player->runTime > start)
    {
        actor->player->skipMarkers.push_back(start);
        std::vector<float> &keys = actor->player->skipMarkers;
        std::sort(keys.begin(), keys.end(), std::less<float>());
    }
}
