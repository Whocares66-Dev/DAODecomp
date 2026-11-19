// Candidate for 0x0046C720 Renderer::SubmissionQueueProgram::BumpVersion. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class SubmissionQueueProgram {
public:
    int pad0[0x10];
    unsigned version;
    void BumpVersion();
};
}

// FUNCTION: 0x0046C720
void Renderer::SubmissionQueueProgram::BumpVersion()
{
    unsigned v = version;
    version = ((v + 1) & 0x7fff) | (v & 0xffff0000);
}
