namespace GraphicsStructures {
struct PHYToBlueprintData {
    int pad0[0x28];
    int unkA0;
    int unkA4;
    int unkA8;
};

class PHYToBlueprintBuilder {
public:
    void SetD6LinearMotion(int a, int b, int c);
private:
    int pad0[0xa];
    PHYToBlueprintData* data28;
};
}

// FUNCTION: 0x005AEED0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6LinearMotion(int a, int b, int c)
{
    if (data28 != 0) {
        data28->unkA0 = a;
        data28->unkA4 = b;
        data28->unkA8 = c;
    }
}
