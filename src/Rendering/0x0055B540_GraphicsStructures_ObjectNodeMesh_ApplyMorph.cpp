// Candidate for 0x0055B540 GraphicsStructures::ObjectNodeMesh::ApplyMorph.

#include "GraphicsStructures/ObjectNode.h" // verified class header (tools/adopt.py)
#include "GraphicsStructures/Morph.h"
namespace GraphicsStructures
{
class RenderSub
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void *GetMaterialInstance();
};

class ObjectNodeMesh
{
  public:
    char pad0[0x14c];
    void *chunk14C;
    char pad1[0x174 - 0x150];
    ObjectNodeMesh *field174;
    char pad2[0x180 - 0x178];
    RenderSub sub180;
    char pad3[0x19c - 0x184];
    int f19c;
    int f1a0;
    void *GetAddress_0xC0();
    void ApplyMorphVertices(void *owner, int a, int b);
    bool ApplyMorph(void *p1, bool p2, int p3);
};
} // namespace GraphicsStructures

// FUNCTION: 0x0055B540
bool GraphicsStructures::ObjectNodeMesh::ApplyMorph(void *p1, bool p2, int p3)
{
    bool result = ((GraphicsStructures::ObjectNode *)this)->GraphicsStructures::ObjectNode::ApplyMorph(p1, p2, p3);
    GraphicsStructures::ObjectNodeMesh *bp = field174;
    if (bp->chunk14C != 0)
    {
        void *key = bp->GetAddress_0xC0();
        GraphicsStructures::Morph::NodeInfo *info =
            ((GraphicsStructures::Morph *)p1)->nodes.FindOrDefault(*(const ECBase::ECString *)key);
        switch (p3)
        {
        case 0:
            info->ApplyMaterialParams(sub180.GetMaterialInstance(), false);
            if (info->vertexStream != 0 && !(unsigned char)p2)
                bp->ApplyMorphVertices(this, bp->f19c, bp->f1a0);
            break;
        case 1:
            info->ApplyMaterialParams(sub180.GetMaterialInstance(), false);
            break;
        case 2:
            info->ApplyMaterialParams(sub180.GetMaterialInstance(), true);
            if (info->vertexStream != 0 && !(unsigned char)p2)
                bp->ApplyMorphVertices(this, bp->f19c, bp->f1a0);
            break;
        }
    }
    return result;
}
