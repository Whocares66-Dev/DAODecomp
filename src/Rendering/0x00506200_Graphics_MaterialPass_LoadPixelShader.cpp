// Candidate for 0x00506200 Graphics::MaterialPass::LoadPixelShader.

#include "Renderer/FrameBufferResource.h"  // verified class header (tools/adopt.py)
namespace Renderer {

}

struct Stub {
    void* GetDword_0x0();
    int GetDword_0x34();
};

struct Renderable {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    void* target;
    unsigned char weak;
    void Release();
    SynchSafePointer& operator=(const SynchSafePointer& other);
    ~SynchSafePointer() { Release(); }
};
}

namespace Graphics {
class MaterialShaderManager {
public:
    static MaterialShaderManager* Get();
    Multithreading::SynchSafePointer<int> GetPixelShader(void* name);
};

class MaterialPass {
public:
    char pad0[0x20];
    int field20[5];
    int unk34;
    char pad38[0xc];
    Multithreading::SynchSafePointer<int> field44;
    char pad4C[4];
    unsigned int unk50;
    char pad54[0x10];
    bool field64;
    bool LoadPixelShader();
};
}

// FUNCTION: 0x00506200
bool Graphics::MaterialPass::LoadPixelShader()
{
    unk50 = 0;
    if (field44.target == 0 && unk34 != 0) {
        Graphics::MaterialShaderManager* mgr = Graphics::MaterialShaderManager::Get();
        Multithreading::SynchSafePointer<int> local = mgr->GetPixelShader(field20);
        if (local.target != 0) {
            Renderable* r = (Renderable*)((Stub*)&local)->GetDword_0x0();
            r->Slot3();
            Renderer::FrameBufferResource* fb = (Renderer::FrameBufferResource*)((Stub*)&local)->GetDword_0x0();
            bool valid = fb->IsValid();
            if (!valid) {
                field64 = valid;
                return false;
            }
            field44 = local;
            Stub* s = (Stub*)((Stub*)&field44)->GetDword_0x0();
            unk50 = s->GetDword_0x34();
            return true;
        }
    }
    return false;
}
