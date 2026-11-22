#include "Graphics/MaterialObjectManager.h"  // verified class header (tools/adopt.py)
namespace Renderer {
class MaterialObjectRef {
public:
    bool SelectSemantic(void* name);
};

class ISubmissionOperation {
public:
    int unk4;
    void* unk8;
    ISubmissionOperation(void* arg);
    virtual ~ISubmissionOperation() {}
    virtual void Execute();
    virtual void ExecuteOnObject(void* object);
    virtual void Get();
};

class SOMaterialObjectInstanceOverride : public ISubmissionOperation {
public:
    void* instanceOverride;
    bool enabled;
    SOMaterialObjectInstanceOverride(const std::wstring* materialObject, const std::wstring* unused, const std::wstring* semantic);
    virtual ~SOMaterialObjectInstanceOverride();
    virtual void ExecuteOnObject(void* object);
    virtual void Get();
};
}

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

// FUNCTION: 0x0046F250
Renderer::SOMaterialObjectInstanceOverride::SOMaterialObjectInstanceOverride(const std::wstring* materialObject, const std::wstring* unused, const std::wstring* semantic)
    : ISubmissionOperation((void*)1)
{
    int zero = 0;
    this->instanceOverride = (void*)zero;
    std::wstring s1(*materialObject);
    std::wstring s2(*unused);
    Graphics::MaterialObjectManager* mgr = Graphics::MaterialObjectManager::Get();
    void* inst = mgr->CreateInstance(&s1);
    this->instanceOverride = inst;
    if (inst == (void*)zero) {
        this->enabled = zero != 0;
    } else {
        this->enabled = true;
        if (semantic != 0) {
            std::wstring s3(*semantic);
            ((MaterialObjectRef*)this->instanceOverride)->SelectSemantic(&s3);
        }
    }
}
