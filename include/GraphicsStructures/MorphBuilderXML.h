#pragma once
#include "XMLParser3000/XMLNodeBuilder.h"

#include "Online/NameValueMap.h"
class Resources;
namespace Graphics
{
class GraphicsDriver;
}

namespace Gff4
{
class ImageView;
}

namespace GraphicsStructures
{
class Morph;

class MorphBuilderXML : public XMLParser3000::XMLNodeBuilder
{
  public:
    MorphBuilderXML(Graphics::GraphicsDriver *owner);                // 0x00587BD0
    virtual Morph *TakeMorph();                                      // 0x00587C20
    virtual ~MorphBuilderXML();                                      // 0x00587C00
    virtual void ReadAttributes(Online::NameValueMap *attributeMap); // 0x00589B70
    virtual XMLParser3000::XMLNodeBuilder *StartChildElement(const wchar_t *name,
                                                             Online::NameValueMap *attributeMap); // 0x005890F0
    virtual bool EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child,
                                 bool *done);   // 0x005899A0
    bool Load(const Resources *resourceHandle); // 0x00589B20
    bool Load(const Gff4::ImageView *source);   // 0x005895D0
    Morph *morph;
    Graphics::GraphicsDriver *owner;
    int parseState; // 0 idle, 1 inside the Morph element, 2 Morph closed, 3 hierarchy failed
};
} // namespace GraphicsStructures
