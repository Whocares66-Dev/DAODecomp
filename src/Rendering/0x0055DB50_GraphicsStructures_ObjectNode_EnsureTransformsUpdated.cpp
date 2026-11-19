namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x154 / 4];
    void* owner;  // at +0x154
    void EnsureTransformsUpdated();
};
}

// FUNCTION: 0x0055DB50
void GraphicsStructures::ObjectNode::EnsureTransformsUpdated()
{
    typedef void (__thiscall *SlotFn)(void*, int);
    int* o = (int*)owner;
    void* p = (void*)o[1];
    SlotFn f = *(SlotFn*)p;
    f(&o[1], 0);
}
