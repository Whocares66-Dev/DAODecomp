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

// From src/Conversation/0x007CD3F0_EC_Cutscene_Actor_ActionSetFog_Reset.cpp
// FUNCTION: 0x007CD3F0
void EC::Cutscene::Actor::ActionSetFog::Reset()
{
    Graphics::SetFogOverride(0);
}

// From src/Conversation/0x007CE6F0_EC_Cutscene_Actor_ActionSetFog_Update.cpp
#define field_0x30 fog.value
// FUNCTION: 0x007CE6F0
void EC::Cutscene::Actor::ActionSetFog::Update(float dt, float tLocal)
{
    struct __declspec(align(16)) FogBlock
    {
        float a, b, c, d;
        float f40;
        float f44;
        float f48;
    } local;
    local.f44 = this->field_0x44;
    *(__m128 *)&local = this->field_0x30;
    local.f40 = this->field_0x40;
    local.f48 = this->field_0x48;
    Graphics::SetFogOverride(this->field_0x28 ? &local : 0);
}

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
