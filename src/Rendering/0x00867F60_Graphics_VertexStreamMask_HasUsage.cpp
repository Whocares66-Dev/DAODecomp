// Candidate for 0x00867F60 Graphics::VertexStreamMask::HasUsage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {

class VertexStreamMask {
public:
    static const unsigned int s_usageBit[14];
    bool HasUsage(int usage) const;
    unsigned int bits;
};

}

// FUNCTION: 0x00867F60
bool Graphics::VertexStreamMask::HasUsage(int usage) const
{
    return (s_usageBit[usage] & bits) != 0;
}
