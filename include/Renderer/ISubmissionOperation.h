#pragma once
#include "ECBase/ECDynArray.h"
namespace Graphics
{
class IRenderableNode;
}

namespace Renderer
{
class SubmissionStage;
class ISubmissionOperation
{
  public:
    virtual ~ISubmissionOperation();
    virtual void Execute(ECBase::ECDynArray<Graphics::IRenderableNode *> *nodes);
    virtual void ExecuteOnObject(Graphics::IRenderableNode *object);
    virtual int Get();

    ISubmissionOperation(int phase);
    static ISubmissionOperation *__cdecl Create(int type, ...);

    SubmissionStage *ownerStage;
    int stagePhase; // which of the stage's lists the operation joins (AddOperation: 0, 1 or 2)
};
} // namespace Renderer

inline Renderer::ISubmissionOperation::~ISubmissionOperation()
{
}
