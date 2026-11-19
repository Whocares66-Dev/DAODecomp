namespace Renderer {

class ISubmissionOperation {
public:
    __declspec(noinline) ISubmissionOperation(void* arg);
    virtual ~ISubmissionOperation();
    virtual void Execute(void* objects);
    virtual void ExecuteOnObject(void* objects);
    virtual void Get(void* objects);

    int unk4;
    void* unk8;
};

class SOSMRenderFadedSpeedTrees : public ISubmissionOperation {
public:
    SOSMRenderFadedSpeedTrees();
    virtual void Execute(void* objects);
    virtual void Get(void* objects);
};

}

Renderer::ISubmissionOperation::ISubmissionOperation(void* arg)
{
    unk4 = 0;
    unk8 = arg;
}

// FUNCTION: 0x0046F570
Renderer::SOSMRenderFadedSpeedTrees::SOSMRenderFadedSpeedTrees() : ISubmissionOperation((void*)2)
{
}
