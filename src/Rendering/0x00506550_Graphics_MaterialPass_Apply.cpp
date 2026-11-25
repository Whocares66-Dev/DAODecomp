#include <vector>
#include "Graphics/GraphicsDriver.h"
#include "Graphics/MaterialParameterBlock.h"


class Core {
public:
    template<class T> __declspec(noalias) void GetVectorRange(T** begin, T** end);
};

namespace Graphics {


class Renderable {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14(unsigned int a, unsigned int b, void* block, GraphicsDriver* device);
};

class StateObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual bool vf8();
};

class Stub {
public:
    int pad[2];
    StateObject* GetDword_0x0();
};


class MaterialPass {
public:
    char pad0[0x3c];
    Stub field3C;
    Stub field44;
    unsigned int unk4C;
    unsigned int unk50;
    char pad54[0x54];
    std::vector<void*> fieldA8;
    char padB4[(0x38) - 4];
    unsigned int unkEC;

    bool ApplyState();
    void ApplyParameters(void* context, void* block);
    bool Apply(void* batch, void* context, int drawArg, void* block, unsigned int force);
};

}

extern unsigned int g_materialApplyGeneration;
extern Graphics::MaterialPass* g_lastAppliedMaterialPass;
namespace Graphics { GraphicsDriver* __cdecl GetCurrentDriver(); }

// FUNCTION: 0x00506550
bool Graphics::MaterialPass::Apply(void* batch, void* context, int drawArg, void* block, unsigned int force)
{
    void** begin;
    void** end;
    bool notSame = this != g_lastAppliedMaterialPass;
    ((Core*)&fieldA8)->GetVectorRange(&begin, &end);
    unsigned int local4C = unk4C;
    unsigned int local50 = unk50;
    GraphicsDriver* device = GetCurrentDriver();
    {
    void** it = begin;
    for (; it < end; ++it) {
        ((Renderable*)*it)->vf14(local4C, local50, block, device);
    }
    }
    g_materialApplyGeneration = g_materialApplyGeneration + 1;
    if (g_materialApplyGeneration == 0xffffffff) {
        g_materialApplyGeneration = 0;
    }
    ApplyParameters(context, block);
    if (notSame) {
        bool b1 = field44.GetDword_0x0()->vf8();
        bool b2 = field3C.GetDword_0x0()->vf8();
        if (!(b1 && b2)) return false;
    } else {
        if (((unkEC | force) & 1) == 0) goto done;
    }
    {
        if (!ApplyState()) return false;
        unsigned int v = unkEC;
        if (v & 1) v = v & 0xfffffffe;
        else v = v | 1;
        unkEC = v;
    }
done:
    ((MaterialParameterBlock*)block)->UploadConstantRanges(device);
    device->DrawBatch((Graphics::Batch *)(batch), drawArg, 0xffffffff, 0, 0);
    return true;
}
