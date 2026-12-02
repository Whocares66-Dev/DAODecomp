#pragma once
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"

namespace GraphicsStructures
{
class ObjectNodePointLight;
}
namespace Renderer
{
class ObjectNodeLightReference;
class LightGroup;
} // namespace Renderer

namespace Renderer
{
class LightList
{
  public:
    union {
        int unk0[2];
        struct
        {
            int comparator;
            unsigned int capacity;
        };
        struct
        {
            int score;
            int count;
        };
    };
    ECBase::ECDynArray<General::SafePointer<ObjectNodeLightReference> > references;

    LightList();                                                  // 0x00464A30
    ~LightList();                                                 // 0x004632D0
    static bool __cdecl LightBefore(const void *, const void *);  // 0x00461EB0
    static bool __cdecl ScoreGreater(const void *, const void *); // 0x004621D0
    struct LightBefore
    {
        bool operator()(General::SafePointer<ObjectNodeLightReference> &left,
                        General::SafePointer<ObjectNodeLightReference> &right) const;
    };
    void SetLimits(int, bool (*)(const void *, const void *));                     // 0x00461F10
    void RefreshBrightness();                                                      // 0x00462790
    void ChooseFor(void *, float, void *, bool, bool, int, int, unsigned, void *); // 0x00463E40
    int AdvanceGroupFades(void *, bool);
    static int __stdcall AdvanceGroupFades(LightGroup &, bool); // 0x00461F20
    void Insert(GraphicsStructures::ObjectNodePointLight *);    // 0x00464A50
    void Erase(GraphicsStructures::ObjectNodePointLight *);
    void Erase(int id); // 0x00464B50
};
} // namespace Renderer
