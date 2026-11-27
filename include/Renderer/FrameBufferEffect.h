#pragma once
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"

class CCArea;

namespace Renderer {
class FrameBufferStage;
class FrameBufferResource;
class FrameBufferFilter;

// A frame-buffer effect: an ordered list of stages (the stage vector's start is at +0x28: GetStage 0x0045F537).
class FrameBufferEffect {
public:
    FrameBufferEffect(const void* name);                      // 0x00461400
    virtual ~FrameBufferEffect();                             // 0x004614B0
    virtual void Run(void* arg);
    static void* Create(void* name);                          // 0x00455910
    static int __cdecl LoadEffectFile(void* name, void* effects);  // 0x0045F1D0
    void EnableDependencies();                                // 0x0045F310
    void Run(int event);                                      // 0x004600B0
    int GetStageCount() const;                                // 0x0045F4E0
    void* GetStage(unsigned int index);                       // 0x0045F500
    void RemoveDependent(FrameBufferEffect* effect);          // 0x0045F610
    void DetachFromRequirements();                            // 0x0045F680
    void BroadcastEvent(int event);                           // 0x0045F770
    void UpdateDependencies(unsigned int flags);              // 0x0045F870
    FrameBufferStage* FindStage(const ECBase::ECString& name);  // 0x0045FA60
    void ReleaseRequirements();                               // 0x0045FAE0
    void DeleteResources();                                   // 0x0045FD50
    void AddResource(void* resource);                         // 0x00460280
    FrameBufferResource* FindResource(const ECBase::ECString* name);  // 0x004602D0
    void AddStage(unsigned int stage);                        // 0x00460370
    bool ParseRunInstruction(FrameBufferFilter* effect, unsigned short* unused) throw();  // 0x004610A0
    unsigned char enabled;                                    // +0x04 (0x004600B0 cmp byte ptr [esi+4], 0)
    char pad5[3];
    ECBase::ECString name;                                    // +0x08 (0x1C bytes)
    ECBase::ECDynArray<FrameBufferStage*> stages;             // +0x24 (first at +0x28; s_default 0x00C1EEB8)
    WStringMap<FrameBufferResource*> resources;               // +0x34 (0x2C bytes)
    ECBase::ECDynArray<FrameBufferEffect*> dependents;        // +0x60 (0x10 bytes)
    ECBase::ECDynArray<FrameBufferEffect*> requirements;      // +0x70 (0x10 bytes)
    unsigned int layer;                                       // +0x80
    int minLod;                                               // +0x84 (0x004600B0 compared with g_graphicsDetailLevel)
    unsigned char availability88;                             // +0x88
    void Refresh();
    void SetEnabled(bool enabled);                            // 0x0045FA10
    void BlendFrom(void* other, float t);
    static void __thiscall SetFloatParameter(CCArea* context, FrameBufferEffect* effect, const wchar_t* name, float value);  // 0x0067A1D0
};
}
