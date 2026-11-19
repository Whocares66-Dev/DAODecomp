// Candidate for 0x0046F080 Renderer::SubmissionClass::SetKeepCopy.

namespace Renderer {
class SubmissionClass {
public:
    int pad0[0x1b];
    unsigned int unk6C;
    void SetKeepCopy(bool keep);
};
}

// FUNCTION: 0x0046F080
void Renderer::SubmissionClass::SetKeepCopy(bool keep)
{
    if (keep) {
        unk6C = unk6C | 8;
        return;
    }
    unk6C = unk6C & 0xfffffff7;
    return;
}
