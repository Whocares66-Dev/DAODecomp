// Candidate for 0x0046CE50 Renderer::SubmissionQueueProgram::Reset. Check: python tools/daocheck.py <this file>

namespace Renderer {
class SubmissionQueueProgram {
public:
    void Clear(bool keep);
    void Reset();
};
}

// FUNCTION: 0x0046CE50
void Renderer::SubmissionQueueProgram::Reset()
{
    Clear(false);
}
