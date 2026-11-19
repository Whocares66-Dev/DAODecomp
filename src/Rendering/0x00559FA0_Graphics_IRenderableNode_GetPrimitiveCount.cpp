namespace GraphicsStructures {
class DrawBatch {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual int GetPrimitiveCount();
};

class ObjectNode {
public:
    DrawBatch* GetDrawBatch();
};
}

namespace Graphics {
class IRenderableNode {
public:
    virtual int GetPrimitiveCount();
};
}

// FUNCTION: 0x00559FA0
int Graphics::IRenderableNode::GetPrimitiveCount()
{
    GraphicsStructures::DrawBatch* b = ((GraphicsStructures::ObjectNode*)((char*)this - 0x180))->GetDrawBatch();
    int n = 0;
    if (b != 0)
        n = b->GetPrimitiveCount();
    return n;
}
