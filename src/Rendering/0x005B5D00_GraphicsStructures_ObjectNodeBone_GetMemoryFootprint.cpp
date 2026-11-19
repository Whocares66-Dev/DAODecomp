namespace GraphicsStructures {
class ObjectNode {
public:
    void GetMemoryFootprint(int* a, int* b);
};
class ObjectNodeBone : public ObjectNode {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};
}

// FUNCTION: 0x005B5D00
void GraphicsStructures::ObjectNodeBone::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int* s = size;
    unsigned int* h = shared;
    *s = 0;
    *h = 0;
    *s += 0x200;
    ObjectNode::GetMemoryFootprint((int*)&size, (int*)&shared);
    *s += (unsigned int)size;
    *h += (unsigned int)shared;
}
