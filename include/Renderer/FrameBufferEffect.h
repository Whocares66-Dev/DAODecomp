#pragma once
#ifdef FindResource
#undef FindResource // windows.h macro: it would rename the member below
#endif
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"

class CCArea;

namespace Renderer
{
class FrameBufferStage;
class FrameBufferResource;
class FrameBufferFilter;

// A frame-buffer effect: an ordered list of stages (the stage vector's start is
// at +0x28: GetStage 0x0045F537).
class FrameBufferEffect
{
  public:
    FrameBufferEffect(const wchar_t *name);                // 0x00461400
    virtual ~FrameBufferEffect();                          // 0x004614B0
    virtual void Run(int event);                           // 0x004600B0
    static FrameBufferEffect *Create(const wchar_t *name); // 0x00455910
    static int __cdecl LoadEffectFile(const ECBase::ECString &name,
                                      ECBase::ECDynArray<FrameBufferEffect *> &effects); // 0x0045F1D0
    void EnableDependencies();                                                           // 0x0045F310
    int GetStageCount() const;                                                           // 0x0045F4E0
    FrameBufferStage *GetStage(unsigned int index);                                      // 0x0045F500
    void RemoveDependent(FrameBufferEffect *effect);                                     // 0x0045F610
    void DetachFromRequirements();                                                       // 0x0045F680
    void BroadcastEvent(int event);                                                      // 0x0045F770
    void UpdateDependencies(unsigned int flags);                                         // 0x0045F870
    FrameBufferStage *FindStage(const ECBase::ECString &name);                           // 0x0045FA60
    void ReleaseRequirements();                                                          // 0x0045FAE0
    void AddResource(FrameBufferResource *resource);                                     // 0x00460280
    FrameBufferResource *FindResource(const ECBase::ECString *name);                     // 0x004602D0
    void AddStage(FrameBufferStage *stage);                                              // 0x00460370
    static bool ParseRunInstruction(FrameBufferFilter *filter,
                                    FrameBufferEffect *effect) throw(); // 0x004610A0
    unsigned char enabled;                                              // +0x04 (0x004600B0 cmp byte ptr [esi+4], 0)
    char pad5[3];
    ECBase::ECString name;                                // +0x08 (0x1C bytes)
    ECBase::ECDynArray<FrameBufferStage *> stages;        // +0x24 (first at +0x28; s_default 0x00C1EEB8)
    WStringMap<FrameBufferResource *> resources;          // +0x34 (0x2C bytes)
    ECBase::ECDynArray<FrameBufferEffect *> dependents;   // +0x60 (0x10 bytes)
    ECBase::ECDynArray<FrameBufferEffect *> requirements; // +0x70 (0x10 bytes)
    unsigned int layer;                                   // +0x80
    int minLod;                                           // +0x84 (0x004600B0 compared with g_graphicsDetailLevel)
    unsigned char availability88;                         // +0x88
    void Refresh();                                       // 0x0045F820
    void SetEnabled(bool enabled);                        // 0x0045FA10
    void BlendFrom(FrameBufferEffect *other, float t);
    static void __thiscall SetFloatParameter(CCArea *context, FrameBufferEffect *effect, const wchar_t *name,
                                             float value); // 0x0067A1D0
    // inline: LoadFBEffectFromGFF 0x00457DF0 compares it (its temporary shifts that
    // function's register choice; the bare member does not match)
    __forceinline ECBase::ECString &GetName()
    {
        return name;
    }
};

FrameBufferEffect *__cdecl FindFrameBufferEffect(const ECBase::ECString &name); // 0x00456E60
void __cdecl QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file,
                                  const ECBase::ECString &effect);
void __cdecl ProcessFBEffectRequests();
} // namespace Renderer

// The effect's resource with a name.
__forceinline Renderer::FrameBufferResource *FindEffectResource(Renderer::FrameBufferEffect *effect,
                                                                const ECBase::ECString &name)
{
    return effect->FindResource(&name);
}
