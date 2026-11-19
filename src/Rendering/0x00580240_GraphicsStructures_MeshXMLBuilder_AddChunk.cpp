// Candidate for 0x00580240 GraphicsStructures::MeshXMLBuilder::AddChunk. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T>
struct vector {
    void push_back(const T& v);
};
}

namespace GraphicsStructures {
class MeshXMLBuilder {
public:
    int pad0[0x30 / 4];
    std::vector<unsigned int> chunks;
    void AddChunk(unsigned int chunkBuilder);
};
}

// FUNCTION: 0x00580240
void GraphicsStructures::MeshXMLBuilder::AddChunk(unsigned int chunkBuilder)
{
    chunks.push_back(chunkBuilder);
}
