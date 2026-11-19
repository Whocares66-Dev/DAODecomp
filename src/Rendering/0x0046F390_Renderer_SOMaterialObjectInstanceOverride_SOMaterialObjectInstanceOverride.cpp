namespace Renderer {
class ISubmissionOperation {
public:
    virtual ~ISubmissionOperation() {}
    virtual void Execute();
    virtual void ExecuteOnObject(void* object);
    virtual void Get();
};

class SOMaterialObjectInstanceOverride : public ISubmissionOperation {
public:
    char pad0[8];
    ISubmissionOperation* subOperation;
    bool enabled;
    virtual ~SOMaterialObjectInstanceOverride();
    virtual void ExecuteOnObject(void* object);
    virtual void Get();
};
}

// FUNCTION: 0x0046F390
Renderer::SOMaterialObjectInstanceOverride::~SOMaterialObjectInstanceOverride()
{
    delete this->subOperation;
    this->subOperation = 0;
}
