namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    void GetMemoryFootprint(int* size, int* extra);
};

class ObjectNodeEmitterGroupBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeEmitterGroupBlueprint();
    void GetMemoryFootprint(int* size, int* extra);
};
}

// FUNCTION: 0x005B3340
void GraphicsStructures::ObjectNodeEmitterGroupBlueprint::GetMemoryFootprint(int* size, int* extra)
{
    int a;
    int b;
    *size = 0;
    *extra = 0;
    *size += 0x150;
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size += a;
    *extra += b;
}
