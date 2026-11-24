#include "ECBase/ECString.h"
#include "VC8StringOperations.h"
#include "Renderer/FBFloat32Resource.h"  // verified class header (tools/adopt.py)

namespace Renderer {
class FrameBufferEffect {
public:
    FrameBufferResource* FindResource(const ECBase::ECString& name);
    static void __stdcall SetFloatParameter(FrameBufferEffect* effect, const wchar_t* name, float value);
private:
    char pad0[0x24];
};

}

// FUNCTION: 0x0067A1D0
void __stdcall Renderer::FrameBufferEffect::SetFloatParameter(FrameBufferEffect* effect, const wchar_t* name, float value)
{
    FrameBufferResource* resource = effect->FindResource(name);
    if (resource != 0 && resource->kind == 3) {
        static_cast<FBFloat32Resource*>(resource)->SetValue(value);
    }
}
