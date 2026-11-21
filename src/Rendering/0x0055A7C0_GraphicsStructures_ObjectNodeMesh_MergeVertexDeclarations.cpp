// Candidate for 0x0055A7C0 GraphicsStructures::ObjectNodeMesh::MergeVertexDeclarations.

namespace GraphicsStructures {

class VertexElement {
public:
    int stream;
    int offset;
    int type;
    int usage;
    int usageIndex;
    int extra;
    VertexElement();
    VertexElement& operator=(const VertexElement& source);
};

unsigned int __cdecl CountVertexElements(void* elements);

class ObjectNodeMesh {
public:
    static void* __stdcall MergeVertexDeclarations(VertexElement* declA, VertexElement* declB);
};

}

// FUNCTION: 0x0055A7C0
void* __stdcall GraphicsStructures::ObjectNodeMesh::MergeVertexDeclarations(GraphicsStructures::VertexElement* declA, GraphicsStructures::VertexElement* declB)
{
    int countA = GraphicsStructures::CountVertexElements(declA);
    int countB = GraphicsStructures::CountVertexElements(declB);
    int total = countA + countB - 1;
    int usageIndex = 0;
    GraphicsStructures::VertexElement* out = new GraphicsStructures::VertexElement[total];
    int limitA = countA - 1;
    if (limitA > 0) {
        GraphicsStructures::VertexElement* dst = out;
        for (int i = 0; i < limitA; ++i) {
            *dst = *declA;
            if (dst->usage == 5) {
                dst->usageIndex = usageIndex++;
            }
            ++declA;
            ++dst;
        }
    }
    if (limitA < total - 1) {
        GraphicsStructures::VertexElement* dst = out + limitA;
        for (int i = limitA; i < total - 1; ++i) {
            *dst = *declB;
            if (dst->usage == 5) {
                dst->usageIndex = usageIndex++;
            }
            ++declB;
            dst->stream = 1;
            ++dst;
        }
    }
    out[total - 1].stream = -1;
    return out;
}
