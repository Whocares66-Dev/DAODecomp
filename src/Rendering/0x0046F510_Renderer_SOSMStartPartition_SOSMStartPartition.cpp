// best attempt, score 4 (0 = match), Claude Sonnet 5.5: NAME: 0x0046F230 Renderer::ISubmissionOperation::`scalar deleting destructor' is the slot-0 entry of SOSMStartPartition's vftable (folded or shared), so the checker wants the derived dtor under the base's name, which the language can't declare. Code bytes are 0 differ (score 4 is only that aux name check). What made the code match: define the base ctor ISubmissionOperation(void*) with a body in the same TU and mark it __declspec(noinline) (unk4=0; unk8=arg). VC then keeps this in edx across the call. The derived ctor is `: ISubmissionOperation(0) { partition = p; }` with member int partition at +0xC. Candidate is in scratch/0x0046F510/candidate.cpp.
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

class SOSMStartPartition : public ISubmissionOperation {
public:
    SOSMStartPartition(int partition);
    virtual void Execute();
    virtual void Get();
    int partition;
};

}

__declspec(noinline) Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

// FUNCTION: 0x0046F510
Renderer::SOSMStartPartition::SOSMStartPartition(int partition)
    : ISubmissionOperation(0)
{
    this->partition = partition;
}
