// Candidate for 0x005B0AA0 GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetMemoryFootprint.

namespace GraphicsStructures {

class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};

class ObjectNodeEmitterTargetBlueprint : public ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};

}

// FUNCTION: 0x005B0AA0
void GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x190;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa += (int)a;
    *pb += (int)b;
}
