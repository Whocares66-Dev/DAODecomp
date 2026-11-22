#define __forceinline __declspec(noinline)
#include "ECBase/ECString.h"
#undef __forceinline

// These legacy headers carry independent dependency declarations.
#define std StageHeaderStd
#include "Renderer/FrameBufferStage.h"
#undef std
#define std EffectsHeaderStd
#define ECBase EffectsHeaderECBase
#include "Renderer/FrameBufferEffects.h"
#undef ECBase
#undef std

class EffectName : public std::wstring {
public:
    __forceinline EffectName(const wchar_t* s) : std::wstring(s) {}
};

namespace Renderer {
class ISubmissionOperation { public: ISubmissionOperation(void*); virtual ~ISubmissionOperation() {} virtual void Execute(void*); };
// Additional nonvirtual operations not yet declared by the effects header.
class FrameBufferEffectOperations : public FrameBufferEffect {
public:
    void FUN_0045F770(int); // FrameBufferEffect::BroadcastEvent
    FrameBufferStage* FUN_0045FA60(const ECBase::ECString&); // FrameBufferEffect::FindStage
};
class SOFBEffectStage : public ISubmissionOperation { public: SOFBEffectStage(wchar_t*, wchar_t*); virtual ~SOFBEffectStage(); virtual void Execute(void*); int pad4[2]; FrameBufferEffect* eventGroup; FrameBufferStage* eventGroup10; unsigned char enabled; };
}
#pragma inline_depth(1)
// FUNCTION: 0x004716A0
Renderer::SOFBEffectStage::SOFBEffectStage(wchar_t* effect, wchar_t* stage) : ISubmissionOperation(0)
{
    eventGroup = 0;
    eventGroup10 = 0;
    enabled = false;
    FrameBufferEffects fbe(1);
    wchar_t* s = effect;
    bool found = s && stage && fbe.LoadAndAdd(&EffectName(s), true) >= 1;
    if (found) {
        FrameBufferEffect* g = fbe.Find(reinterpret_cast<EffectsHeaderECBase::ECString*>(&EffectName(s)));
        if (g) {
            FrameBufferEffect* remove = g;
            reinterpret_cast<Core*>(&fbe.effects)->VectorRemoveValue(reinterpret_cast<void**>(&remove));
            eventGroup = g;
            static_cast<FrameBufferEffectOperations*>(g)->FUN_0045F770(0);
            FrameBufferStage* p = static_cast<FrameBufferEffectOperations*>(eventGroup)->FUN_0045FA60(reinterpret_cast<const ECBase::ECString&>(EffectName(stage)));
            if (p) { eventGroup10 = p; enabled = true; }
            else { delete eventGroup; eventGroup = 0; }
        }
    }
}





