namespace Renderer {
class SubmissionClass;

class SubmissionCondition {
public:
    virtual void Release(int freeMemory);
    SubmissionClass* owner;
};

class SubmissionClass {
public:
    int pad0[0x1b];
    unsigned int unk6C;
    int unk70;
    SubmissionCondition* condition;
    void SetCondition(SubmissionCondition* cond);
};
}

// FUNCTION: 0x0046F110
void Renderer::SubmissionClass::SetCondition(SubmissionCondition* cond)
{
    if (condition != 0) {
        condition->Release(1);
    }
    condition = cond;
    cond->owner = this;
}
