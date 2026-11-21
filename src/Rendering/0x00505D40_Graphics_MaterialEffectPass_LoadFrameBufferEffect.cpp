namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
    void BroadcastEvent(int flag);
    int GetStageCount();
    void* FindStage(void* name);
};

class FrameBufferEffects {
public:
    FrameBufferEffects(unsigned int reserve);
    ~FrameBufferEffects();
    unsigned int LoadAndAdd(void* name, bool enabled);
    FrameBufferEffect* Find(void* name);
    int pad0[5];
};
}

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    void FUN_004571A0(unsigned int n);
    template<class T> void VectorReserveIfLarger(unsigned int size);
    template<class T> void VectorRemoveValue(T value);
    template<class T> void VectorClear(bool b);
};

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
    Core stages;
};

}

// FUNCTION: 0x00505D40
bool Graphics::MaterialEffectPass::LoadFrameBufferEffect(void* effectName)
{

    Renderer::FrameBufferEffects local(1);
    if (local.LoadAndAdd(effectName, true) >= 1) {
        Renderer::FrameBufferEffect* found = local.Find(effectName);
        if (found != 0) {
            Renderer::FrameBufferEffect* value = found;
            reinterpret_cast<Core*>(&local)->VectorRemoveValue<void*>((void*)&value);
            if (field_0x114 != 0) {
                delete field_0x114;
                stages.VectorClear<unsigned int>(false);
            }
            field_0x114 = found;
            found->BroadcastEvent(0);
            unsigned int count = field_0x114->GetStageCount();
            stages.VectorReserveIfLarger<unsigned int>(count);
            return true;
        }
    }
    return false;
}

