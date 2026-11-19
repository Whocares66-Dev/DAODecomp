// Candidate for 0x005B0590 GraphicsStructures::ObjectNodeUsePointBlueprint::GetMemoryFootprint.

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};

class ObjectNodeUsePointBlueprint : public ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};
}

// FUNCTION: 0x005B0590
void GraphicsStructures::ObjectNodeUsePointBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x130;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa += (int)a;
    *pb += (int)b;
}
