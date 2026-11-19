// Candidate for 0x00867F20 Graphics::VertexStreamMask::AddColor. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {

class VertexStreamMask {
public:
    void AddUsage(int usage);
    unsigned int usage;
    unsigned int texcoordSets;
    unsigned char colourSets;
    void AddColor(int index);
};

}

// FUNCTION: 0x00867F20
void Graphics::VertexStreamMask::AddColor(int index)
{
    AddUsage(10);
    colourSets |= (unsigned char)(1 << index);
}
