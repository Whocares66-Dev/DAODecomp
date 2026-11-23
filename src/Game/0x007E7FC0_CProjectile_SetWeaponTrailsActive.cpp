#include <vector>
#include <intrin.h>
#include "GraphicsStructures/ObjectNode.h"
// The effect header carries its own minimal vector declaration.
#define vector EffectHeaderVector
#include "SEffectsHolder.h"
#undef vector

extern "C" int atexit(void (__cdecl* func)(void));
namespace Graphics { struct IRenderableNode { virtual ~IRenderableNode(); }; }

namespace GraphicsStructures {
struct ObjectNodeWeapontrail : ObjectNode, Graphics::IRenderableNode {
    int pad2[(0x1c0 - 0x184) / 4];
    bool active;
    bool visible;
    bool fading;
    bool finished;
    int pad3[(0x1d4 - 0x1c4) / 4];
    float fadeTime;

    void SetActive(bool on)
    {
        if (active != on) {
            finished = false;
            active = on;
            visible = on;
            fading = !on;
            if (fading)
                fadeTime = 0.0f;
        }
    }
};
}
struct AnimModelLods { int pad; GraphicsStructures::Object* gfx; };
struct AnimBase { int pad[6]; AnimModelLods* modelLods; };

struct TrailVector : ObjectNodeStorage::Array<Graphics::IRenderableNode*> {
    TrailVector(unsigned n) : ObjectNodeStorage::Array<Graphics::IRenderableNode*>(n) {}
    void resize(unsigned n);
};

class CProjectile {
public:
    int pad0[0x70 / 4];
    char fxStorage[sizeof(SEffectsHolder)];
    char pad1[0x480 - 0x70 - sizeof(SEffectsHolder)];
    int attachedVfxHandle;

    void SetWeaponTrailsActive(bool active);
};

// FUNCTION: 0x007E7FC0
void CProjectile::SetWeaponTrailsActive(bool active)
{
    if (attachedVfxHandle == -1) {
        SEffectsHolder& fx = *reinterpret_cast<SEffectsHolder*>(fxStorage);
        GraphicsStructures::Object* gfx = reinterpret_cast<AnimBase*>(fx.GetAnimation())->modelLods->gfx;
        if (gfx != 0) {
            static TrailVector s_trailObjects(0);
            s_trailObjects.resize(0);
            typedef void (__thiscall *CollectNodes)(GraphicsStructures::Object*, int, ObjectNodeStorage::Array<Graphics::IRenderableNode*>*);
            reinterpret_cast<CollectNodes>((*reinterpret_cast<void***>(gfx))[26])(gfx, 0x15, &s_trailObjects);
            for (unsigned int i = 0; i < s_trailObjects.size(); ++i) {
                if (!(i < s_trailObjects.size())) _invalid_parameter_noinfo();
                Graphics::IRenderableNode** p = s_trailObjects.first + i;
                _ReadWriteBarrier();
                GraphicsStructures::ObjectNodeWeapontrail* trail = static_cast<GraphicsStructures::ObjectNodeWeapontrail*>(*p);
                trail->SetActive(active);
            }
        }
    }
}
