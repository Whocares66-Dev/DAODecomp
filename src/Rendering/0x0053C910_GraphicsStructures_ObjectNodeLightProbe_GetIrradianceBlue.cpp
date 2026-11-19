// Candidate for 0x0053C910 GraphicsStructures::ObjectNodeLightProbe::GetIrradianceBlue. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodeLightProbe {
public:
    int pad0[0x174 / 4];
    char *unk174;
    float *GetIrradianceBlue();
};
}

// FUNCTION: 0x0053C910
float *GraphicsStructures::ObjectNodeLightProbe::GetIrradianceBlue()
{
    return (float *)(this->unk174 + 0x1e0);
}
