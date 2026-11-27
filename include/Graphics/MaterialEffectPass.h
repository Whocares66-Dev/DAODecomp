#pragma once
#include "Graphics/MaterialPass.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace Renderer { class FrameBufferEffect; class FrameBufferStage; }

namespace Graphics {
// A pass that runs a frame-buffer effect's stages. Size 0x128, vftable 0x00AF4370.
class MaterialEffectPass : public MaterialPass {
public:
    MaterialEffectPass();                                          // 0x005064B0
    virtual ~MaterialEffectPass();                                 // 0x00504E30
    virtual bool Load();                                           // 0x00505EC0
    virtual bool Apply(void* batch, void* context, void* drawArg, MaterialParameterBlock* block, unsigned int force);  // 0x00504AE0
    virtual bool Validate();                                       // 0x00503970
    virtual void Rebind() {}                                       // 0x005BDCF0
    virtual bool vf1C() { return false; }                           // 0x005C5E80

    bool AddStage(const ECBase::ECString& stage);                   // 0x00504EB0
    bool AddAllStages();                                            // 0x00505E50
    bool LoadFrameBufferEffect(const ECBase::ECString& effect);     // 0x00505D40
    void SetName(const ECBase::ECString& name);                     // the folded empty 0x00455850

    Renderer::FrameBufferEffect* effect;                            // +0x114 (0x00505D40)
    ECBase::ECDynArray<Renderer::FrameBufferStage*> stages;         // +0x118 (first +0x11C: 0x00504AE0)
};
}
