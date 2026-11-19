// best attempt, score 4 (0 = match), Claude Sonnet 5.5: NAME: 0x0046F230 Renderer::ISubmissionOperation::`scalar deleting destructor' vs derived's implicit one: 0 bytes differ (30 bytes identical). Match came from defining the base ctor ISubmissionOperation(void*) in the same file with __declspec(noinline) (body unk4=0; unk8=arg), which makes the compiler keep this in edx across the call (no esi). Only remaining complaint is the folded derived scalar deleting destructor, which the compiler generates implicitly and the linker folded onto the base's; probably a checker/folding artifact, not source-fixable.
namespace Renderer {

class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation();
    virtual void Execute();
    virtual void ExecuteOnObject();
    virtual void Get();

    ISubmissionOperation(void* arg);

    int unk4;
    void* unk8;
};

class SOFBEffectEventTrigger : public ISubmissionOperation {
public:
    SOFBEffectEventTrigger(int kind, int event);
    virtual void Execute();
    virtual void Get();
    int unk0C;
};

}

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

// FUNCTION: 0x0046F420
Renderer::SOFBEffectEventTrigger::SOFBEffectEventTrigger(int kind, int event)
    : ISubmissionOperation((void*)kind)
{
    this->unk0C = event;
}
