#pragma once

#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)

namespace Renderer {
class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute(void* nodes);
    virtual void ExecuteOnObject();
    virtual void Get();

    __declspec(noinline) ISubmissionOperation(void* arg);

    int unk4;
    void* unk8;
};
}

namespace Renderer {
class SQObject;

class SOMaterialSort : public Renderer::ISubmissionOperation {
public:
    struct Less {
        bool operator()(SQObject* const&, SQObject* const&) const;
    };

    virtual void Execute(void* nodes);  // override slot 1, matched, 0x00472230
    SOMaterialSort();
    virtual void Get();
    bool Less(void* a, void* b) const;
};
}

