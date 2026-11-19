namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(int* a, int* b);
};

class ObjectNodeLightProbeBlueprint {
public:
    void GetMemoryFootprint(int* outBytes, int* outSecondBytes);
    int unk0[0x144 / 4];
    int envMapNameSize;
};
}

// FUNCTION: 0x0055F790
void GraphicsStructures::ObjectNodeLightProbeBlueprint::GetMemoryFootprint(int* outBytes, int* outSecondBytes)
{
    int* pa = outBytes;
    int* pb = outSecondBytes;
    *pa = 0;
    *pb = 0;
    *pa = *pa + 0x220;
    *pa = *pa + envMapNameSize * 2;
    ((ObjectNodeBlueprint*)this)->GetMemoryFootprint((int*)&outBytes, (int*)&outSecondBytes);
    *pa = *pa + (int)outBytes;
    *pb = *pb + (int)outSecondBytes;
}
