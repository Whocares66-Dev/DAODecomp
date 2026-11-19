namespace Graphics {

class VertexStreamMask {
public:
    void AddUsage(int usage);
    void AddTexCoord(int set);
    unsigned int bits;
    unsigned int texcoordSets;
    unsigned char colourSets;
};

}

// FUNCTION: 0x00867F00
void Graphics::VertexStreamMask::AddTexCoord(int set)
{
    AddUsage(5);
    texcoordSets |= 1u << set;
}
