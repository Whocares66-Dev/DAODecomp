#pragma once
#include "Renderer/ISubmissionOperation.h"

#include "Graphics/MaterialSemantic.h" // verified class header (tools/adopt.py)

namespace Renderer
{
class SQObject;

class SOMaterialSort : public Renderer::ISubmissionOperation
{
  public:
    struct Less
    {
        bool operator()(SQObject *const &, SQObject *const &) const;
    };

    virtual void Execute(void *nodes); // override slot 1, matched, 0x00472230
    SOMaterialSort();
    virtual int Get();
    bool Less(void *a, void *b) const;
};
} // namespace Renderer
