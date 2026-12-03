#pragma once

namespace Renderer
{
class ISubmissionOperation
{
  public:
    virtual ~ISubmissionOperation();
    virtual void Execute(void *objects);
    virtual void ExecuteOnObject(void *object);
    virtual int Get();

    ISubmissionOperation(void *arg);
    static ISubmissionOperation *Create(int type, void *a, void *b, void *c);

    int ownerStage;
    void *stagePhase;
};
} // namespace Renderer

inline Renderer::ISubmissionOperation::~ISubmissionOperation()
{
}
