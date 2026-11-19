// Candidate for 0x00867F50 Graphics::VertexStreamMask::SetColors.

namespace Graphics {
class VertexStreamMask {
public:
    unsigned int usage;
    unsigned int texcoordSets;
    unsigned char colourSets;
    void SetColors(unsigned char value);
};
}

// FUNCTION: 0x00867F50
void Graphics::VertexStreamMask::SetColors(unsigned char value)
{
    colourSets = value;
}
