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

#undef field_0x30
