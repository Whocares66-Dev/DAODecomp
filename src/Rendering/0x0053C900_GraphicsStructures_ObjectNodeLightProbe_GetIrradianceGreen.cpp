// Candidate for 0x0053C900 GraphicsStructures::ObjectNodeLightProbe::GetIrradianceGreen. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodeLightProbe {
public:
    int pad0[0x174 / 4];
    char *unk174;
    float *GetIrradianceGreen();
};
}

// FUNCTION: 0x0053C900
float *GraphicsStructures::ObjectNodeLightProbe::GetIrradianceGreen()
{
    return (float *)(this->unk174 + 0x1a0);
}
