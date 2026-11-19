// Candidate for 0x0053C8F0 GraphicsStructures::ObjectNodeLightProbe::GetIrradianceRed. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodeLightProbe {
public:
    int pad0[93];
    int unk174;
    float* GetIrradianceRed();
};
}

// FUNCTION: 0x0053C8F0
float* GraphicsStructures::ObjectNodeLightProbe::GetIrradianceRed()
{
    return (float*)(this->unk174 + 0x160);
}
