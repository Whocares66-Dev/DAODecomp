#pragma once
#include "Graphics/MaterialObjectManager.h"

namespace Renderer {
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
    union { void* instanceOverride; ISubmissionOperation* subOperation; };
    bool enabled;
    SOMaterialObjectInstanceOverride(const std::wstring* materialObject, const std::wstring* unused, const std::wstring* semantic);
    virtual ~SOMaterialObjectInstanceOverride();
    virtual void ExecuteOnObject(void* object);
    virtual void Get();
};
}
