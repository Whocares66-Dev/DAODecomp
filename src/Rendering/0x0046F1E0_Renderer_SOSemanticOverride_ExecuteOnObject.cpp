#include "MaterialObjectRef.h"  // verified class header (tools/adopt.py)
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

class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute();
    virtual void ExecuteOnObject();
    virtual void Get();

    int unk4;
    void* unk8;
};

class SOSemanticOverride : public ISubmissionOperation {
public:
    virtual void ExecuteOnObject(void* object);
    virtual void Get();

    int fieldC;
    int field10;
    int field14;
};
}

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
