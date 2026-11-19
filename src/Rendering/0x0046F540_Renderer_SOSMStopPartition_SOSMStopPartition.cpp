// Candidate for 0x0046F540 Renderer::SOSMStopPartition::SOSMStopPartition. Check: python tools/daocheck.py <this file>

namespace Renderer {

class ISubmissionOperation {
public:
    ISubmissionOperation(int kind);
    int kind;
    virtual ~ISubmissionOperation();
    virtual void Execute();
    virtual void ExecuteOnObject();
    virtual void Get();
};

class SOSMStopPartition : public ISubmissionOperation {
public:
    SOSMStopPartition();
    virtual void Execute();
    virtual void Get();
};

}

// Variant: base ctor out of line, touches this (so its register use is visible to the backend).
__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(int k) : kind(k) {}

// FUNCTION: 0x0046F540
Renderer::SOSMStopPartition::SOSMStopPartition() : ISubmissionOperation(2)
{
}
