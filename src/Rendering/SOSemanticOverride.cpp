#include "../../include/Renderer/SOSemanticOverride.h"

namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg) { unk4 = 0; unk8 = arg; }

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetSemanticOverride(void* material, int clearAfterRender);
};
}

namespace Renderer {
class RenderObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual MaterialObjectRef* GetMaterialObjectRef();
};
}

// From src/Rendering/0x0046F130_Renderer_SOSemanticOverride_SOSemanticOverride.cpp
// FUNCTION: 0x0046F130
Renderer::SOSemanticOverride::SOSemanticOverride(wchar_t* semantic)
    : ISubmissionOperation((void*)1)
{
    field10 = 0;
    fieldC = -1;
    std::wstring name(semantic);
    field14 = Graphics::MaterialSemantic::NameToId(name);
}

// From src/Rendering/0x0046F1E0_Renderer_SOSemanticOverride_ExecuteOnObject.cpp
// FUNCTION: 0x0046F1E0
void Renderer::SOSemanticOverride::ExecuteOnObject(void* object)
{
    MaterialObjectRef* r = ((Renderer::RenderObject*)object)->GetMaterialObjectRef();
    if (r != 0) {
        typedef int (MaterialObjectRef::*SlotQuery)();
        SlotQuery query = reinterpret_cast<SlotQuery>(&MaterialObjectRef::CallShaderSlot3);
        int slot = (r->*query)();
        int cur = this->fieldC;
        if (cur == -1 || cur != slot) {
            this->fieldC = slot;
            this->field10 = (int)r->FindMaterialById(this->field14);
        }
        void* m = (void*)this->field10;
        if (m != 0) {
            ((Graphics::MaterialObjectInstance*)r)->SetSemanticOverride(m, 1);
        }
    }
}
