#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ObjectNodePointLight.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetModelComponents();
    void SetLightColor(const float* rgba);
};
}
}


// FUNCTION: 0x007D0C00
void EC::Cutscene::Actor::SetLightColor(const float* rgba)
{
    ECBase::ECDynArray<GraphicsStructures::ILight*>* c = (ECBase::ECDynArray<GraphicsStructures::ILight*>*)GetModelComponents();
    if (c != 0) {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i) {
            GraphicsStructures::ILight* p = *c->GetOrDefault(i);
            // The caller consumes the integer returned in EAX by ILight slot 0x10.
            typedef int (__thiscall *LightKind)(GraphicsStructures::ILight*);
            if ((*reinterpret_cast<LightKind**>(p))[4](p) == 1)
                ((GraphicsStructures::ObjectNodePointLight*)((char*)p - 0x180))->SetColor(rgba);
        }
    }
}
