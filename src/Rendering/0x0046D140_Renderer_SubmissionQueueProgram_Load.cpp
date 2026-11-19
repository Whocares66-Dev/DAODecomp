namespace Renderer {
class SubmissionQueueProgram {
public:
    int pad0[0x10];
    void Clear(bool clearAll);
    bool LoadXml(void* name);
    bool Load(void* name, bool clearFirst);
};
}

// FUNCTION: 0x0046D140
bool Renderer::SubmissionQueueProgram::Load(void* name, bool clearFirst)
{
    if (clearFirst) {
        Clear(true);
    }
    return LoadXml(name);
}
