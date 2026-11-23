#pragma once
#include "Renderer/ISubmissionOperation.h"
#include "Graphics/MaterialObjectManager.h"

namespace Renderer {
inline ISubmissionOperation::~ISubmissionOperation() {}

class SOMaterialObjectInstanceOverride : public ISubmissionOperation {
public:
    union { void* instanceOverride; ISubmissionOperation* subOperation; };
    bool enabled;
    SOMaterialObjectInstanceOverride(const std::wstring* materialObject, const std::wstring* unused, const std::wstring* semantic);
    virtual ~SOMaterialObjectInstanceOverride();
    virtual void ExecuteOnObject();
    void ExecuteOnObject(void* object);
    virtual void Get();
};
}
