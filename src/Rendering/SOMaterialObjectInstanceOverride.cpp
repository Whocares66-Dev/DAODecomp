#include "../../include/Renderer/SOMaterialObjectInstanceOverride.h"

inline Renderer::ISubmissionOperation::~ISubmissionOperation() {}

namespace Renderer {
class MaterialObjectRef {
public:
    bool SelectSemantic(void* name);
};
}

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetInstanceOverride(void* override, int clearAfterRender);
};
}

namespace Graphics {
class RenderObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual MaterialObjectInstance* GetMaterialObjectInstance();
};
}

#include <stddef.h>
namespace {
typedef Renderer::SOMaterialObjectInstanceOverride StdLayoutClass0;
typedef char StdOffset0_instanceOverride[offsetof(StdLayoutClass0, instanceOverride) == 0xC ? 1 : -1];
typedef char StdOffset0_enabled[offsetof(StdLayoutClass0, enabled) == 0x10 ? 1 : -1];
}

// From src/Rendering/0x0046F250_Renderer_SOMaterialObjectInstanceOverride_SOMaterialObjectInstanceOverride.cpp
// FUNCTION: 0x0046F250
Renderer::SOMaterialObjectInstanceOverride::SOMaterialObjectInstanceOverride(const ECBase::ECString* materialObject, const ECBase::ECString* unused, const ECBase::ECString* semantic)
    : ISubmissionOperation((void*)1)
{
    int zero = 0;
    this->instanceOverride = (void*)zero;
    ECBase::ECString s1(*materialObject);
    ECBase::ECString s2(*unused);
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    void* inst = mgr->CreateInstance(&s1);
    this->instanceOverride = inst;
    if (inst == (void*)zero) {
        this->enabled = zero != 0;
    } else {
        this->enabled = true;
        if (semantic != 0) {
            ECBase::ECString s3(*semantic);
            ((MaterialObjectRef*)this->instanceOverride)->SelectSemantic(&s3);
        }
    }
}

// From src/Rendering/0x0046F360_Renderer_SOMaterialObjectInstanceOverride_ExecuteOnObject.cpp
// FUNCTION: 0x0046F360
void Renderer::SOMaterialObjectInstanceOverride::ExecuteOnObject(void* object)
{
    Graphics::MaterialObjectInstance* inst =
        ((Graphics::RenderObject*)object)->GetMaterialObjectInstance();
    if (this->enabled && inst != 0) {
        inst->SetInstanceOverride(this->instanceOverride, 1);
    }
}

// From src/Rendering/0x0046F390_Renderer_SOMaterialObjectInstanceOverride_SOMaterialObjectInstanceOverride.cpp
// FUNCTION: 0x0046F390
Renderer::SOMaterialObjectInstanceOverride::~SOMaterialObjectInstanceOverride()
{
    delete this->subOperation;
    this->subOperation = 0;
}

