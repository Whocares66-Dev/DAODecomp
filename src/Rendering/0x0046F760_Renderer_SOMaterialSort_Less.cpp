#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class MaterialObjectInstance {
public:
    char pad0[0xc];
    MaterialSemantic* sem0c;
    char pad10[0x3c - 0x10];
    MaterialSemantic* sem3c;
    char pad40[4];
    MaterialObjectInstance* inst44;
    void* ResolveShader();
};
}

class Stub {
public:
    void* GetAddress_0x4();
    int GetDword_0x0();
};

namespace Renderer {

class ISortable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Graphics::MaterialObjectInstance* GetMaterial();
};

class SOMaterialSort {
public:
    static bool __stdcall Less(void* a, void* b);
};

}

// FUNCTION: 0x0046F760
bool __stdcall Renderer::SOMaterialSort::Less(void* a, void* b)
{
    Graphics::MaterialObjectInstance* x = ((ISortable*)a)->GetMaterial();
    Graphics::MaterialObjectInstance* y = ((ISortable*)b)->GetMaterial();
    void* pvVar1;
    void* pvVar2;
    Graphics::MaterialSemantic* s;
    if (x->inst44 != 0) {
        pvVar1 = x->inst44->ResolveShader();
    } else {
        s = x->sem3c;
        if (s == 0) {
            s = x->sem0c;
        }
        pvVar1 = (void*)s->GetTechnique();
    }
    if (y->inst44 != 0) {
        pvVar2 = y->inst44->ResolveShader();
    } else {
        s = y->sem3c;
        if (s == 0) {
            s = y->sem0c;
        }
        pvVar2 = (void*)s->GetTechnique();
    }
    int d = (int)pvVar1 - (int)pvVar2;
    if (d == 0) {
        void* p = ((Stub*)x)->GetAddress_0x4();
        int iVar3 = ((Stub*)p)->GetDword_0x0();
        void* q = ((Stub*)y)->GetAddress_0x4();
        int iVar4 = ((Stub*)q)->GetDword_0x0();
        int d2 = iVar3 - iVar4;
        if (d2 == 0) {
            return (int)a < (int)b;
        }
        return d2 < 0;
    }
    return d < 0;
}
