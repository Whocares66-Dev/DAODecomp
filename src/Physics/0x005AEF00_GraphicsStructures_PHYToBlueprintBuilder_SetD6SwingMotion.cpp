namespace GraphicsStructures {
struct PHYToBlueprintData {
    int pad0[0x2b];
    int unkAC;
    int unkB0;
};

class PHYToBlueprintBuilder {
public:
    void SetD6SwingMotion(int a, int b);
private:
    int pad0[0xa];
    PHYToBlueprintData* data28;
};
}

// FUNCTION: 0x005AEF00
void GraphicsStructures::PHYToBlueprintBuilder::SetD6SwingMotion(int a, int b)
{
    if (data28 != 0) {
        data28->unkAC = a;
        data28->unkB0 = b;
    }
}
