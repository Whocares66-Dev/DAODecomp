namespace Renderer {
class SubmissionQueueProgram {
public:
    int pad0[0x38 / 4];
    unsigned flags38;
    void RebuildFilteredPasses();
    void SetActiveList(int active);
    void UpdateFilteredPasses();
};
}

// FUNCTION: 0x0046CFD0
void Renderer::SubmissionQueueProgram::UpdateFilteredPasses()
{
    if (flags38 & 1) {
        RebuildFilteredPasses();
        SetActiveList(1);
        flags38 &= 0xfffffffe;
    }
}
