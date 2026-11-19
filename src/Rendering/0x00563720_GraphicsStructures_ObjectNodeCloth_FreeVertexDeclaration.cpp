// Candidate for 0x00563720 GraphicsStructures::ObjectNodeCloth::FreeVertexDeclaration.

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void FreeVertexDeclaration();
private:
    int pad0[0x3f0 / 4];
    void* vertexDeclaration;
};

}

// FUNCTION: 0x00563720
void GraphicsStructures::ObjectNodeCloth::FreeVertexDeclaration()
{
    if (vertexDeclaration) {
        operator delete(vertexDeclaration);
    }
}
