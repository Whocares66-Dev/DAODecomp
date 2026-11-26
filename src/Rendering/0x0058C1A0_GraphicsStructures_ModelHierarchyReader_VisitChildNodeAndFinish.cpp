// Candidate for 0x0058C1A0 GraphicsStructures::ModelHierarchyReader::VisitChildNodeAndFinish. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodeEmitterBlueprint {
public:
    void FinishLoading();
};

class ModelHierarchyReader {
public:
    bool VisitNodeChildren(void* node);
    bool VisitChildNodeAndFinish(void* node);
};
}

// FUNCTION: 0x0058C1A0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNodeAndFinish(void* node)
{
    VisitNodeChildren(node);
    ((ObjectNodeEmitterBlueprint*)node)->FinishLoading();
    return true;
}
