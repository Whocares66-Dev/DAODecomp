// best attempt, score 4 (0 = match), Claude Sonnet 5.5: NAME: 0x0046F230 Renderer::ISubmissionOperation::`scalar deleting destructor' cannot be right as the SOSMBlurPartition vftable slot 0 target: it is the linker-folded identical dtor of the derived class. Code is 0 bytes differ (score 4 only from that name). Key trick: give the base ctor ISubmissionOperation(void*) a visible __declspec(noinline) body (unk4=0; unk8=(int)unused) in the same file; then the compiler keeps this in edx across the call (no push esi). Derived has implicit dtor.
namespace Renderer {

class ISubmissionOperation {
public:
    ISubmissionOperation(void* unused);
    virtual ~ISubmissionOperation();
    virtual void Execute(void* objects);
    virtual void ExecuteOnObject(void* object);
    virtual void Get(void* attribute);
    int unk4;
    int unk8;
};

class SOSMBlurPartition : public ISubmissionOperation {
public:
    SOSMBlurPartition(int partition);
    virtual void Execute(void* objects);
    virtual void Get(void* attribute);
    int partition;
};

}

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* unused)
{
    unk4 = 0;
    unk8 = (int)unused;
}

// FUNCTION: 0x0046F5A0
Renderer::SOSMBlurPartition::SOSMBlurPartition(int partition)
    : ISubmissionOperation((void*)0)
{
    this->partition = partition;
}
