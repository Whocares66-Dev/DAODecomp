#pragma once
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"

namespace GraphicsStructures { class ObjectNodePointLight; }
namespace Renderer { class ObjectNodeLightReference; }

namespace Renderer {
class LightList {
public:
    union {
        int unk0[2];
        struct { int comparator; unsigned int capacity; };
        struct { int score; int count; };
    };
    ECBase::ECDynArray<General::SafePointer<ObjectNodeLightReference> > references;

    LightList();
    ~LightList();
    static bool ScoreGreater(const void*, const void*);
    void SetLimits(int, bool (*)(const void*, const void*));
    void RefreshBrightness();
    void ChooseFor(void*, float, void*, bool, int, int, int, unsigned, void*);
    int AdvanceGroupFades(void*, bool);
    void Insert(GraphicsStructures::ObjectNodePointLight*);
    void Erase(GraphicsStructures::ObjectNodePointLight*);
    void Erase(int id);  // 0x00464B50
};
}
