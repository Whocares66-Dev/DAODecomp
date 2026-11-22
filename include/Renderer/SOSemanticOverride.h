#pragma once
#define pad pad[14]; wstring(const wchar_t*); typedef wchar_t WideStorage
#include "Graphics/MaterialSemantic.h"
#undef pad
#include "MaterialObjectRef.h"

namespace Renderer {
class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute();
    virtual void ExecuteOnObject(void* object);
    virtual void Get();
    ISubmissionOperation(void* arg);
    int unk4;
    void* unk8;
};

class SOSemanticOverride : public ISubmissionOperation {
public:
    SOSemanticOverride(wchar_t* semantic);
    virtual void ExecuteOnObject(void* object);
    virtual void Get();
    int fieldC;
    int field10;
    int field14;
};
}
