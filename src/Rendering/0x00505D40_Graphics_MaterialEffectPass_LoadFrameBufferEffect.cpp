// Complete the shared declaration with the two nonvirtual members used by this pass.
#define BlendFrom(other, t) BlendFrom(other, t); void BroadcastEvent(int event); int GetStageCount() const
#include "Renderer/FrameBufferEffects.h"
#undef BlendFrom
namespace Graphics {

class MaterialPass {
public:
    virtual ~MaterialPass();
private:
    int pad0[24];
    bool field_0x64;
};

class MaterialEffectPass : public MaterialPass {
public:
    bool LoadFrameBufferEffect(void* effectName);
private:
    int pad1[43];
    Renderer::FrameBufferEffect* field_0x114;
    ECBase::ECDynArray<unsigned int> stages;
};

}

// FUNCTION: 0x00505D40
bool Graphics::MaterialEffectPass::LoadFrameBufferEffect(void* effectName)
{

    Renderer::FrameBufferEffects local(1);
    if (local.LoadAndAdd(effectName, true) >= 1) {
        Renderer::FrameBufferEffect* found = local.Find(static_cast<ECBase::ECString*>(effectName));
        if (found != 0) {
            Renderer::FrameBufferEffect* value = found;
            reinterpret_cast<Core*>(&local)->VectorRemoveValue(reinterpret_cast<void**>(&value));
            if (field_0x114 != 0) {
                delete field_0x114;
                stages.Clear(false);
            }
            field_0x114 = found;
            found->BroadcastEvent(0);
            unsigned int count = field_0x114->GetStageCount();
            reinterpret_cast<Core*>(&stages)->VectorReserveIfLarger(count);
            return true;
        }
    }
    return false;
}

