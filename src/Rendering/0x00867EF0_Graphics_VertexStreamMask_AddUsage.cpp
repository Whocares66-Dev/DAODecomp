// Candidate for 0x00867EF0 Graphics::VertexStreamMask::AddUsage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {

class VertexStreamMask {
public:
    static const unsigned int s_usageBit[14];
    void AddUsage(int usage);
    unsigned int bits;
};

}

// FUNCTION: 0x00867EF0
void Graphics::VertexStreamMask::AddUsage(int usage)
{
    bits |= s_usageBit[usage];
}
