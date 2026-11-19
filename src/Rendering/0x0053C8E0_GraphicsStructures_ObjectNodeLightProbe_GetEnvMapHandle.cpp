// Candidate for 0x0053C8E0 GraphicsStructures::ObjectNodeLightProbe::GetEnvMapHandle. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodeLightProbe {
public:
    int pad0[0x174 / 4];
    char *envMapBase;
    void *GetEnvMapHandle();
};
}

// FUNCTION: 0x0053C8E0
void *GraphicsStructures::ObjectNodeLightProbe::GetEnvMapHandle()
{
    return envMapBase + 0x14c;
}
