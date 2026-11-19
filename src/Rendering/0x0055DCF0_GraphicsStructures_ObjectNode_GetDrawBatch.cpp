namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    int pad0[0x120 / 4];
    void* drawBatch;  // at +0x120
};

class ObjectNode {
public:
    int pad0[0x16c / 4];
    void* drawBatch;  // at +0x16C
    int pad1[(0x174 - 0x170) / 4];
    ObjectNodeBlueprint* blueprint;  // at +0x174
    void* GetDrawBatch();
};
}

// FUNCTION: 0x0055DCF0
void* GraphicsStructures::ObjectNode::GetDrawBatch()
{
    if (drawBatch != 0) {
        return drawBatch;
    }
    return blueprint->drawBatch;
}
