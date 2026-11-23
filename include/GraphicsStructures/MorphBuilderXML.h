#pragma once
#include "XMLParser3000/XMLNodeBuilder.h"
namespace GraphicsStructures {
class MorphBuilderXML : public XMLParser3000::XMLNodeBuilder {
public:
    MorphBuilderXML(void* owner);
    virtual void* TakeMorph();
    virtual ~MorphBuilderXML();
    virtual void ReadAttributes(void* attributeMap);
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    bool Load(const void* resourceHandle);
    char* unk10;
    void* owner;
    int unk18;
};
}

