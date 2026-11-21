#include "Renderer/FrameBufferResource.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void* target;
    int unk4;
    T* GetDword_0x0();
    void Release();
    SynchSafePointer& operator=(const SynchSafePointer& other);
    ~SynchSafePointer();
};
template<class T> inline SynchSafePointer<T>::~SynchSafePointer() { Release(); }
}

class Stub {
public:
    void* GetDword_0x0();
    unsigned int GetDword_0x34();
};

class VirtualObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

namespace Renderer {

}

namespace Graphics {
class MaterialShaderManager {
public:
    static MaterialShaderManager* Get();
    Multithreading::SynchSafePointer<int> GetVertexShader(void* name);
};

class MaterialPass {
public:
    char pad0[0x18];
    int unk18;
    char pad1C[0x3c - 0x1c];
    Multithreading::SynchSafePointer<int> field3C;
    char pad40[0x4c - 0x44];
    unsigned int unk4C;
    char pad50[0x64 - 0x50];
    bool field_0x64;
    bool LoadVertexShader();
};
}

// FUNCTION: 0x00506110
bool Graphics::MaterialPass::LoadVertexShader()
{
    unk4C = 0;
    if (field3C.target != 0 || unk18 == 0) {
        return false;
    }
    Graphics::MaterialShaderManager* m = Graphics::MaterialShaderManager::Get();
    Multithreading::SynchSafePointer<int> tmp = m->GetVertexShader((char*)this + 4);
    if (tmp.target != 0) {
        VirtualObj* v = (VirtualObj*)tmp.GetDword_0x0();
        v->v3();
        Renderer::FrameBufferResource* fb = (Renderer::FrameBufferResource*)tmp.GetDword_0x0();
        bool valid = fb->IsValid();
        if (!valid) {
            field_0x64 = valid;
            return false;
        }
        field3C = tmp;
        Stub* g = (Stub*)field3C.GetDword_0x0();
        unk4C = g->GetDword_0x34();
        return true;
    }
    return false;
}
