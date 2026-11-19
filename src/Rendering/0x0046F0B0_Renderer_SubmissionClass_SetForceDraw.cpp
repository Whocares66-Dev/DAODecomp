// Candidate for 0x0046F0B0 Renderer::SubmissionClass::SetForceDraw. Check: python tools/daocheck.py <this file>

namespace Renderer {
class SubmissionClass {
public:
    int pad0[0x1b];
    unsigned int unk6C;
    void SetForceDraw(bool force);
};
}

// FUNCTION: 0x0046F0B0
void Renderer::SubmissionClass::SetForceDraw(bool force)
{
    if (force) {
        unk6C |= 0x20;
        return;
    }
    unk6C &= ~0x20u;
}
