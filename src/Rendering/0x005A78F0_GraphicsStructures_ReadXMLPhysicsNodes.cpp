#include <string.h>
// Candidate for 0x005A78F0 GraphicsStructures::ReadXMLPhysicsNodes.

class GraphicsStructures
{
  public:
    void ReadXMLPhysicsNodes(void *xmlNode, void *ref);
    void ReadXMLPhysicsNodes(void **xmlNodePtr, void *ref);
};

// FUNCTION: 0x005A78F0
void GraphicsStructures::ReadXMLPhysicsNodes(void **xmlNodePtr, void *ref)
{
    void *node;
    memcpy(&node, xmlNodePtr, sizeof(node));
    ReadXMLPhysicsNodes(node, ref);
}
