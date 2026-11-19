namespace GraphicsStructures {
class ObjectNode {
public:
    void GetMemoryFootprint(int* a, int* b);
};

class MeshParticle {
};

template<class T> class ObjectNodeEmitterMesh {
public:
    void GetMemoryFootprint(unsigned int* a, unsigned int* b);
private:
    char pad0[0x570];
};
}

// FUNCTION: 0x005832B0
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::GetMemoryFootprint(unsigned int* a, unsigned int* b)
{
    unsigned int* pa = a;
    unsigned int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa = *pa + 0x570;
    reinterpret_cast<ObjectNode*>(this)->GetMemoryFootprint((int*)&a, (int*)&b);
    *pa = *pa + (unsigned int)a;
    *pb = *pb + (unsigned int)b;
}
