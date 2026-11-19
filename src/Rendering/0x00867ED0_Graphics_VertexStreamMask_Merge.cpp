// Candidate for 0x00867ED0 Graphics::VertexStreamMask::Merge. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {

class VertexStreamMask {
public:
    static const unsigned int s_usageBit[14];
    void Merge(const VertexStreamMask& other);
    unsigned int usage;
    unsigned int texcoordSets;
    unsigned char colourSets;
};

}

// FUNCTION: 0x00867ED0
void Graphics::VertexStreamMask::Merge(const Graphics::VertexStreamMask& other)
{
    usage |= other.usage;
    texcoordSets |= other.texcoordSets;
    colourSets |= other.colourSets;
}
