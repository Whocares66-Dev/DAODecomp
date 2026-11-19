namespace GraphicsStructures {

class ObjectNode {
public:
    void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};

class ObjectNodeLinked : public ObjectNode {
public:
    void GetMemoryFootprint(unsigned int* a, unsigned int* b);
};

}

// FUNCTION: 0x00550050
void GraphicsStructures::ObjectNodeLinked::GetMemoryFootprint(unsigned int* a, unsigned int* b)
{
    unsigned int* pb = b;
    unsigned int* pa = a;
    *pa = 0;
    *pb = 0;
    *pa = *pa + 0x520;
    ObjectNode::GetMemoryFootprint((unsigned int*)&a, (unsigned int*)&b);
    *pa = *pa + (unsigned int)a;
    *pb = *pb + (unsigned int)b;
}
