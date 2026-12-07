#pragma once
namespace Graphics { class IRenderableNode; }

namespace Renderer
{
class ISubmissionOperation
{
  public:
    virtual ~ISubmissionOperation();
    virtual void Execute(void *objects);
    virtual void ExecuteOnObject(Graphics::IRenderableNode *object);
    virtual int Get();

    ISubmissionOperation(void *arg);
    static ISubmissionOperation *__cdecl Create(int type, ...);

    int ownerStage;
    void *stagePhase;
};
} // namespace Renderer

inline Renderer::ISubmissionOperation::~ISubmissionOperation()
{
}
