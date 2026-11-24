#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ObjectNodePointLight.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetModelComponents();
    void SetLightIntensity(float intensity);
};
}
}


// FUNCTION: 0x007D0C80
void EC::Cutscene::Actor::SetLightIntensity(float intensity)
{
    ECBase::ECDynArray<GraphicsStructures::ILight*>* c = (ECBase::ECDynArray<GraphicsStructures::ILight*>*)GetModelComponents();
    if (c != 0) {
        unsigned n = c->size();
        for (unsigned i = 0; i < n; ++i) {
            GraphicsStructures::ILight* p = *c->GetOrDefault(i);
            // ILight::vf10 (slot 4) returns a kind code here; its verified declaration is void.
            if (reinterpret_cast<int (__thiscall *)(GraphicsStructures::ILight*)>((*reinterpret_cast<void***>(p))[4])(p) == 1)
                ((GraphicsStructures::ObjectNodePointLight*)((char*)p - 0x180))->SetIntensity(intensity);
        }
    }
}





