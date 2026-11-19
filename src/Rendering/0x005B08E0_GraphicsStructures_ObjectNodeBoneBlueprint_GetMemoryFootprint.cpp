namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};
class ObjectNodeBoneBlueprint : public ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};
}

// FUNCTION: 0x005B08E0
void GraphicsStructures::ObjectNodeBoneBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x200;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa += (int)a;
    *pb += (int)b;
}
