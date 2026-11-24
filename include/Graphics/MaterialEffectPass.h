#pragma once
#include "Graphics/MaterialTechnique.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace Renderer { class FrameBufferEffect; class FrameBufferStage; }

namespace Graphics {
// A pass that runs a frame-buffer effect's stages. vftable 0x00AF4370 (from the exe): the MaterialPass slots with its
// own deleting destructor 0x00505D20, Load 0x00505EC0, Apply 0x00504AE0, Validate 0x00503970 (GetMemoryFootprint and
// ApplyParameter are MaterialPass's). 0x128 bytes (MaterialPassTemp::BuildEffectPass 0x0050B0C0's new); constructor
// 0x005064B0. Its own fields are not declared yet.
class MaterialEffectPass : public MaterialPass {
public:
    MaterialEffectPass();
    bool AddStage(const ECBase::ECString& stage);                   // 0x00504EB0
    bool AddAllStages();                                            // 0x00505E50
    bool LoadFrameBufferEffect(const ECBase::ECString& effect);     // 0x00505D40
    void SetName(const ECBase::ECString& name);                     // the folded empty 0x00455850
    // Apply's real slot takes (int, int, int, void* block, int) and returns bool (ret 0x14), which MaterialPass's
    // `virtual void Apply()` does not say: declared here without the slot until the base is corrected.
    bool Apply(int a, int b, int c, void* block, int flags);        // 0x00504AE0: RunOwnEvent on every stage
    Renderer::FrameBufferEffect* effect;                            // +0x114 (0x00505D40)
    ECBase::ECDynArray<Renderer::FrameBufferStage*> stages;         // +0x118 (first +0x11C: 0x00504AE0)
};
}
