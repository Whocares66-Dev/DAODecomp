#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"

class CCArea;

namespace Renderer {
class FrameBufferStage;
class FrameBufferResource;

// A frame-buffer effect: an ordered list of stages (the stage vector's start is at +0x28: GetStage 0x0045F537).
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
    virtual void Run(void* arg);
    void Run(int event);                                      // 0x004600B0
    int GetStageCount() const;                                // 0x0045F4E0
    void BroadcastEvent(int event);                           // 0x0045F770
    FrameBufferStage* FindStage(const ECBase::ECString& name);  // 0x0045FA60
    FrameBufferResource* FindResource(const ECBase::ECString* name);  // 0x004602D0
    unsigned char enabled;                                    // +0x04 (0x004600B0 cmp byte ptr [esi+4], 0)
    char pad5[3];
    ECBase::ECString name;
    ECBase::ECDynArray<FrameBufferStage*> stages;                // +0x24 (first at +0x28; s_default 0x00C1EEB8)
    WStringMap<FrameBufferResource*> resources;                  // +0x34 (0x2C bytes)
    int pad60[(0x84 - 0x60) / 4];
    int minLod;                                               // +0x84 (0x004600B0 compared with g_graphicsDetailLevel)
    unsigned char availability88;
    void Refresh();
    void SetEnabled(bool enabled);
    void BlendFrom(void* other, float t);
    static void __thiscall SetFloatParameter(CCArea* context, FrameBufferEffect* effect, const wchar_t* name, float value);  // 0x0067A1D0
};
}
