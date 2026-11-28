#include "ECBase/ECDynArray.h"
#include <GraphicsStructures/VertexElement.h>

namespace GraphicsStructures
{
unsigned int GetVertexStride(VertexElement *elements);
}

namespace GraphicsStructures
{
class ObjectNodeMesh
{
  public:
    virtual ~ObjectNodeMesh();
    virtual void *LockVertexBuffer(VertexElement **a, unsigned *b);
    virtual void *LockIndexBuffer(unsigned *, unsigned *);
    virtual void UnlockVertexBuffer();
    bool SetVertexPositions(ECBase::ECDynArray<float> *positions);
};
} // namespace GraphicsStructures

// FUNCTION: 0x0055ABD0
bool GraphicsStructures::ObjectNodeMesh::SetVertexPositions(ECBase::ECDynArray<float> *positions)
{
    unsigned count = (unsigned)positions->size();
    if (count % 3 != 0)
        return false;
    bool result = false;
    unsigned stride;
    unsigned size;
    VertexElement *declaration;
    char *data = (char *)LockVertexBuffer(&declaration, &size);
    stride = GetVertexStride(declaration);
    unsigned quotient = (int)size / (int)stride;
    if (quotient > (unsigned)positions->size() / 3)
    {
        UnlockVertexBuffer();
        return false;
    }
    {
        VertexElement *decl = (VertexElement *)declaration;
        if (decl->stream != -1)
        {
            while (decl->usage != 0)
            {
            }
            int offset = decl->unk4;
            int tri = (int)((unsigned)positions->size() / 3);
            if (tri > 0)
            {
                for (int j = 0; j < tri; ++j)
                {
                    float *dst = (float *)(data + offset + j * stride);
                    dst[0] = *positions->GetOrDefault(j * 3);
                    dst[1] = *positions->GetOrDefault(j * 3 + 1);
                    dst[2] = *positions->GetOrDefault(j * 3 + 2);
                }
            }
            result = true;
        }
        UnlockVertexBuffer();
        return result;
    }
}
