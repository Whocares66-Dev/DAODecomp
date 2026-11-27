#pragma once
#include "XMLParser3000/XMLNodeBuilder.h"
namespace GraphicsStructures {
class MorphBuilderXML : public XMLParser3000::XMLNodeBuilder {
public:
    MorphBuilderXML(void* owner);                                                  // 0x00587BD0
    virtual void* TakeMorph();                                                     // 0x00587C20
    virtual ~MorphBuilderXML();                                                    // 0x00587C00
    virtual void ReadAttributes(void* attributeMap);                               // 0x00589B70
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);      // 0x005890F0
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);    // 0x005899A0
    bool Load(const void* resourceHandle);                                         // 0x00589B20
    // GFF4 overload (address library misnames it GraphicsStructures::Morph::Load; takes MorphBuilderXML* this).
    bool FUN_005895D0(const void* pair);
    char* unk10;
    void* owner;
    int unk18;
};
}

