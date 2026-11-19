namespace GraphicsStructures {
class ObjectNode {
public:
    void GetMemoryFootprint(int* a, int* b);
};
class ObjectNodeCrust : public ObjectNode {
public:
    void GetMemoryFootprint(int* a, int* b);
};
}

// FUNCTION: 0x0057B9A0
void GraphicsStructures::ObjectNodeCrust::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x190;
    ObjectNode::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa += (int)a;
    *pb += (int)b;
}
