// Candidate for 0x005A78E0 GraphicsStructures::ReadXMLModelNodes. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

class GraphicsStructures
{
  public:
    void ReadXMLModelNodes(void *xmlNode, void *ref);
    void ReadXMLModelNodes(void **nodeRef, void *ref);
};

// FUNCTION: 0x005A78E0
void GraphicsStructures::ReadXMLModelNodes(void **nodeRef, void *ref)
{
    ReadXMLModelNodes(*nodeRef, ref);
}
