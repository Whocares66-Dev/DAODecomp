// Candidate for 0x0058C940 GraphicsStructures::ModelHierarchyReader::VisitLightProbeNode. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {
class ObjectNodeLightProbeBlueprint {
public:
    void LoadEnvMap(void* envMap);
    int unk0[0x144 / 4];
};

class ModelHierarchyReader {
public:
    bool VisitNodeChildren(void* node);
    bool VisitLightProbeNode(void* probeNode);
};
}

// FUNCTION: 0x0058C940
bool GraphicsStructures::ModelHierarchyReader::VisitLightProbeNode(void* probeNode)
{
    VisitNodeChildren(probeNode);
    ObjectNodeLightProbeBlueprint* p = (ObjectNodeLightProbeBlueprint*)probeNode;
    if (*(int*)((char*)probeNode + 0x144) != 0) {
        p->LoadEnvMap((char*)probeNode + 0x130);
    }
    return true;
}
