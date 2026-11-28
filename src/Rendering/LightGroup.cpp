#include "Renderer/LightGroup.h"
#include "Renderer/LightList.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "Eclipse/IGraphicsInternal.h"
#include <vector>
#include "Renderer/LightSlot.h"
#include "ECBase/ECDynArray.h"

namespace Renderer
{
struct LightSlotLess
{
    bool operator()(LightSlot *left, LightSlot *right) const
    {
        return LightList::LightBefore(reinterpret_cast<void *>(left->light.Get()->unk18),
                                      reinterpret_cast<void *>(right->light.Get()->unk18));
    }
};
} // namespace Renderer

template <>
void std::_Sort<Renderer::LightSlot **, int, Renderer::LightSlotLess>(Renderer::LightSlot **, Renderer::LightSlot **,
                                                                      int, Renderer::LightSlotLess);

extern "C" void __cdecl _invalid_parameter_noinfo(void);

extern Eclipse::IGraphicsInternal *g_graphics;

extern Renderer::LightSlot *DAT_00C1EF24;

// FUNCTION: 0x00462320
Renderer::LightSlot *Renderer::LightGroup::SlotAt(unsigned int index)
{
    LightSlot **slot;
    if (index < slots.InlineSize())
        slot = &slots.ElementAt(index);
    else
        slot = &DAT_00C1EF24;
    return *slot;
}

// FUNCTION: 0x0046AD40
void Renderer::LightGroup::RemoveSlot(unsigned int index)
{
    LightSlot *slot;
    LightSlot **entry;
    if (index < slots.InlineSize())
        entry = &slots.ElementAt(index);
    else
        entry = &DAT_00C1EF24;
    slot = *entry;
    delete slot;
    slots.RemoveAt(index);
}

// From src/Rendering/0x0046AD90_Renderer_LightGroup_AdvanceFades.cpp
// FUNCTION: 0x0046AD90
int Renderer::LightGroup::AdvanceFades(unsigned char force)
{
    static const float s_fadeOutSeconds = 0.25f;
    if (size() == 0)
        return 0;
    int removed = 0;
    int i = (int)size() - 1;
    while (i >= 0)
    {
        LightSlot **p;
        if ((unsigned int)i < size())
            p = (LightSlot **)&(*this)[i];
        else
            p = &DAT_00C1EF24;
        LightSlot *slot = *p;
        if (slot->light.target == 0)
        {
            RemoveSlot((unsigned int)i);
        }
        else
        {
            int st = slot->fadeState;
            if (st != 2)
            {
                float f = g_graphics->frameSeconds + slot->fadeSeconds;
                slot->fadeSeconds = f;

                if (force != 0 || f > s_fadeOutSeconds)
                {
                    if (st == 1)
                    {
                        slot->fadeState = 2;
                        slot->fadeSeconds = 0.0f;
                    }
                    else if (st == 3)
                    {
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

// FUNCTION: 0x0046AE60
void Renderer::LightGroup::Sort()
{
    std::sort(slots.begin(), slots.end(), LightSlotLess());
}

// FUNCTION: 0x0046AEB0
void Renderer::LightGroup::Clear(unsigned char freeStorage)
{
    unsigned int count = (unsigned int)slots.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        LightSlot *slot = slots.ElementAt(i);
        delete slot;
    }
    if (freeStorage != 0)
    {
        slots.clear();
        std::vector<LightSlot *>().swap(slots);
    }
    else
    {
        slots.resize(0, 0);
    }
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

// FUNCTION: 0x0046B150
void Renderer::LightGroup::AddLight(const General::SafePointer<ObjectNodeLightReference> &choice, bool chosen,
                                    bool fade)
{
    LightSlot *slot = new LightSlot(choice, chosen, fade);
    slots.push_back(slot);
}
