#include <string.h>
#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    bool BuildVertexDeclaration(void* vertexElements);
    void FreeVertexDeclaration();
private:
    __forceinline VertexElement* Elem(int off) {
        return vertexDeclaration + off;
    }
    int pad0[0x3f0 / 4];
    VertexElement* vertexDeclaration;
};

unsigned int __cdecl CountVertexElements(void* elements);

}

namespace D3DDriver {
unsigned int __cdecl GetVertexElementTypeSize(int type);
}

// FUNCTION: 0x00563E20
bool GraphicsStructures::ObjectNodeCloth::BuildVertexDeclaration(void* vertexElements)
{
    int off;
    unsigned int count;
    FreeVertexDeclaration();
    count = CountVertexElements(vertexElements);
    vertexDeclaration = new VertexElement[count];
    if (vertexDeclaration == 0) {
        return false;
    }
    memcpy(vertexDeclaration, vertexElements, count * sizeof(VertexElement));
    if (count - 1 > 0) {
        vertexElements = (void*)1;
        for (off = 0; (unsigned int)off < count - 1; ++off) {
            if (Elem(off)->usage == 0 || Elem(off)->usage == 3) {
                int diff = D3DDriver::GetVertexElementTypeSize(Elem(off)->unk8) - D3DDriver::GetVertexElementTypeSize(2);
                Elem(off)->unk8 = 2;
                if ((unsigned int)vertexElements < count) {
                    unsigned int rem = count - (unsigned int)vertexElements;
                    int o = off + 1;
                    do {

                        VertexElement* p = Elem(o);
                        if (p->stream != -1) {
                            p->unk4 -= (int)diff;
                        }
                        ++o;
                        --rem;
                    } while (rem != 0);
                }
            }
            vertexElements = (void*)((int)vertexElements + 1);
        }
    }
    return true;
}

