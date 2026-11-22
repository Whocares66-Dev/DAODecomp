#include <intrin.h>
#include "Renderer/LightSlot.h"
#include "Renderer/ShaderControlBooleans.h"
extern Renderer::LightSlot* DAT_00C1EF24;
extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace std {
template<class T> class vector { public:
    int pad; T* first; T* last; T* end;
    __forceinline unsigned size() const { return first ? last-first : 0; }
    __forceinline bool empty() const { return !first || last-first == 0; }
    __forceinline T& operator[](unsigned i) { if (i < size()) { unsigned n=size(); switch((unsigned)(i < n)) { case 0: _invalid_parameter_noinfo(); break; } T* p = first; _ReadBarrier(); return p[i]; } return *(T*)&DAT_00C1EF24; }
};
}
namespace Math { struct Vector4f { float x, y, z, w; }; }
namespace Renderer {
class LightGroup { public: std::vector<LightSlot*> slots; };
class LightState { public:
    LightGroup dynamicGroup, staticGroup, probeGroup, ambientGroup; Math::Vector4f lightParams[13];
    void SetShaderControlBooleans(ShaderControlBooleans*, bool);
};
}
// FUNCTION: 0x0046BE70
void Renderer::LightState::SetShaderControlBooleans(ShaderControlBooleans* booleans, bool asFloat)
{
    bool value = !dynamicGroup.slots.empty() && dynamicGroup.slots[0]->fadeState != 0;
    booleans->SetBoolean(0, asFloat, value);
    value = staticGroup.slots.size() > 1 && staticGroup.slots[1]->fadeState != 0;
    booleans->SetBoolean(1, asFloat, value);
    value = staticGroup.slots.size() > 2 && staticGroup.slots[2]->fadeState != 0;
    booleans->SetBoolean(2, asFloat, value);
    value = lightParams[3].w > 0.0f;
    booleans->SetBoolean(3, asFloat, value);
}
