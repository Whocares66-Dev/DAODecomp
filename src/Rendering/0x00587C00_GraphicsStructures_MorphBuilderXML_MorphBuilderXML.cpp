// Candidate for 0x00587C00 GraphicsStructures::MorphBuilderXML::~MorphBuilderXML. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "XMLParser3000/XMLNodeBuilder.h"  // verified class header (tools/adopt.py)
namespace XMLParser3000 {

}

namespace GraphicsStructures {
class MorphBuilderXML : public XMLParser3000::XMLNodeBuilder {
public:
    void* unk10;
    int unk14;
    void* unk18;
    virtual ~MorphBuilderXML();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void* TakeMorph();
};
}

// FUNCTION: 0x00587C00
GraphicsStructures::MorphBuilderXML::~MorphBuilderXML()
{
    unk10 = 0;
    unk18 = 0;
}
