// Candidate for 0x0057F640 GraphicsStructures::MeshChunkXMLBuilder::TakeMeshChunk. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {

class MeshChunkXMLBuilder {
public:
    int pad0[6];     // +0x00 .. +0x17
    void* meshChunk; // +0x18
    void* TakeMeshChunk();
};

}

// FUNCTION: 0x0057F640
void* GraphicsStructures::MeshChunkXMLBuilder::TakeMeshChunk()
{
    void* result = meshChunk;
    meshChunk = 0;
    return result;
}
