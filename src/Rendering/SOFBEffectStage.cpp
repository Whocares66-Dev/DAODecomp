#include "../../include/Renderer/SOFBEffectStage.h"

inline Renderer::ISubmissionOperation::~ISubmissionOperation() {}

class EffectName : public std::wstring {
public:
    __forceinline EffectName(const wchar_t* s) : std::wstring(s) {}
};

namespace Renderer {
class FrameBufferEffectOperations : public FrameBufferEffect {
public:
    void FUN_0045F770(int); // FrameBufferEffect::BroadcastEvent
    FrameBufferStage* FUN_0045FA60(const ECBase::ECString&); // FrameBufferEffect::FindStage
};
}

// From src/Rendering/0x004716A0_Renderer_SOFBEffectStage_SOFBEffectStage.cpp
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

// From src/Rendering/0x00471830_Renderer_SOFBEffectStage_Execute.cpp
// FUNCTION: 0x00471830
void Renderer::SOFBEffectStage::Execute(void* objects)
{
    if (this->enabled != 0) {
        reinterpret_cast<FrameBufferEventGroup*>(this->eventGroup10)->RunOwnEvent();
    }
}

// From src/Rendering/0x00471850_Renderer_SOFBEffectStage_SOFBEffectStage.cpp
// FUNCTION: 0x00471850
Renderer::SOFBEffectStage::~SOFBEffectStage()
{
    if (this->eventGroup) {
        delete this->eventGroup;
        this->eventGroup = 0;
    }
}
