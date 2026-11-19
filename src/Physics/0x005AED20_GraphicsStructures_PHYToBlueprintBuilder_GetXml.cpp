namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void GetXml(void* outWString);
};
}

class WStringBuilder {
public:
    void FUN_004C3F90(int);
};

// FUNCTION: 0x005AED20
void GraphicsStructures::PHYToBlueprintBuilder::GetXml(void* outWString)
{
    ((WStringBuilder*)outWString)->FUN_004C3F90(0);
}
