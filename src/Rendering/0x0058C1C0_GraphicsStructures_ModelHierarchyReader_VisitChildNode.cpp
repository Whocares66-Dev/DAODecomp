// Candidate for 0x0058C1C0 GraphicsStructures::ModelHierarchyReader::VisitChildNode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ModelHierarchyReader {
public:
    bool VisitNodeChildren(void* node);
    bool VisitChildNode(void* node);
};
}

// FUNCTION: 0x0058C1C0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNode(void* node)
{
    VisitNodeChildren(node);
    return true;
}
