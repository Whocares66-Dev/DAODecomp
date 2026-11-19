// Candidate for 0x0046F0D0 Renderer::SubmissionClass::HasIncludes. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class SubmissionClass {
public:
    int pad0[0x6c / 4];
    unsigned int unk6C;
    bool HasIncludes();
};
}

// FUNCTION: 0x0046F0D0
bool Renderer::SubmissionClass::HasIncludes()
{
    unsigned char r = (unsigned char)(unk6C >> 4) & (unsigned char)1;
    return r;
}
