// Candidate for 0x008527E0 XMLParser3000::XMLNodeBuilder::EndChildElement. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    bool EndChildElement(void* name, void* child, unsigned char* handled);
};
}

// FUNCTION: 0x008527E0
bool XMLParser3000::XMLNodeBuilder::EndChildElement(void* name, void* child, unsigned char* handled)
{
    *handled = 1;
    return false;
}
