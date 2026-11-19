namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

namespace GraphicsStructures {
class ObjectNodePointLightBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    virtual ~ObjectNodePointLightBlueprint();
    virtual void GetMemoryFootprint(int* outBytes, int* outSecondBytes);
};
}

// FUNCTION: 0x0055F1E0
void GraphicsStructures::ObjectNodePointLightBlueprint::GetMemoryFootprint(int* outBytes, int* outSecondBytes)
{
    int* p1 = outBytes;
    int* p2 = outSecondBytes;
    *p1 = 0;
    *p2 = 0;
    *p1 += 0x160;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&outBytes, (int*)&outSecondBytes);
    *p1 += (int)outBytes;
    *p2 += (int)outSecondBytes;
}
