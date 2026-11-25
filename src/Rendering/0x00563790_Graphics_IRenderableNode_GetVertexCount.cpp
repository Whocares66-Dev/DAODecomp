#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {


// Draw batch: slot 9 (+0x24) is called as the vertex count query.
class DrawBatch {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual int vf24();
};
}

namespace Graphics {

}

static __forceinline int CountOf(GraphicsStructures::DrawBatch* b)
{
    int n = 0;
    if (b) n = b->vf24();
    return n;
}

// FUNCTION: 0x00563790
int Graphics::IRenderableNode::GetVertexCount()
{
    GraphicsStructures::ObjectNode* node = (GraphicsStructures::ObjectNode*)((char*)this - 0x180);
    return CountOf((GraphicsStructures::DrawBatch*)node->GetDrawBatch());
}
