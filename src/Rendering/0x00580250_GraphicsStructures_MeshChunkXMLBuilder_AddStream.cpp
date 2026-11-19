// Candidate for 0x00580250 GraphicsStructures::MeshChunkXMLBuilder::AddStream. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
template<class T> struct vector {
    void push_back(const T& value);
};
}

namespace GraphicsStructures {

class MeshChunkXMLBuilder {
public:
    int pad0[15];                        // +0x00 .. +0x3B
    std::vector<unsigned int> streamIds; // +0x3C
    void AddStream(unsigned int streamBuilder);
};

}

// FUNCTION: 0x00580250
void GraphicsStructures::MeshChunkXMLBuilder::AddStream(unsigned int streamBuilder)
{
    streamIds.push_back(streamBuilder);
}
