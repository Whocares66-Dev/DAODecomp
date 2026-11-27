#include "Renderer/LightGroup.h"
#include <vector>
#include "Renderer/LightSlot.h"
#include "ECBase/ECDynArray.h"

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct GraphicsStub {
    char pad0[0x3c];
    float frameStep;
};

extern GraphicsStub* g_graphics;

extern Renderer::LightSlot* DAT_00C1EF24;

// From src/Rendering/0x0046AD90_Renderer_LightGroup_AdvanceFades.cpp
// FUNCTION: 0x0046AD90
int Renderer::LightGroup::AdvanceFades(unsigned char force)
{
    static const float s_fadeOutSeconds = 0.25f;
    if (size() == 0)
        return 0;
    int removed = 0;
    int i = (int)size() - 1;
    while (i >= 0) {
        LightSlot** p;
        if ((unsigned int)i < size())
            p = (LightSlot**)&(*this)[i];
        else
            p = &DAT_00C1EF24;
        LightSlot* slot = *p;
        if (slot->light.target == 0) {
            RemoveSlot((unsigned int)i);
        } else {
            int st = slot->fadeState;
            if (st != 2) {
                float f = g_graphics->frameStep + slot->fadeSeconds;
                slot->fadeSeconds = f;

                if (force != 0 || f > s_fadeOutSeconds) {
                    if (st == 1) {
                        slot->fadeState = 2;
                        slot->fadeSeconds = 0.0f;
                    } else if (st == 3) {
                        RemoveSlot((unsigned int)i);
                        removed = removed + 1;
                    }
                }
            }
        }
        i = i - 1;
    }
    return removed;
}

// FUNCTION: 0x0046AFD0
Renderer::LightGroup::LightGroup() : slots(0)
{
}

// From src/Rendering/0x0046AFE0_Renderer_LightGroup_ClearKeepStorage.cpp
// FUNCTION: 0x0046AFE0
void Renderer::LightGroup::ClearKeepStorage()
{
    Clear(0);
}

// From src/Rendering/0x0046AFF0_Renderer_LightGroup_LightGroup.cpp
// FUNCTION: 0x0046AFF0
Renderer::LightGroup::~LightGroup()
{
    ClearKeepStorage();
}
