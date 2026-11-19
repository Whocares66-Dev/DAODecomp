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

class SOMaterialSort : public ISubmissionOperation {
public:
    SOMaterialSort();
    virtual void Execute(void* nodes);
    virtual void Get();
};

}

// base ctor body (matched at 0x0046F0E0 elsewhere); kept so the call preserves ecx
Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

// FUNCTION: 0x0046F4F0
Renderer::SOMaterialSort::SOMaterialSort() : ISubmissionOperation(0)
{
}
