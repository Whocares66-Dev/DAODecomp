#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/Morph.h"
#include "Online/NameValueMap.h"
#include "XMLParser3000/XMLNodeBuilder.h"

namespace Gff4
{
class StructReader;
}

namespace GraphicsStructures
{
class StreamDataXMLBuilder;

class MorphNodeXMLBuilder : public XMLParser3000::XMLNodeBuilder
{
  public:
    MorphNodeXMLBuilder(Graphics::GraphicsDriver *owner);            // 0x005888A0
    virtual Morph::NodeInfo *vf18();                                 // 0x00818630
    virtual ~MorphNodeXMLBuilder();                                  // 0x00588410
    virtual void ReadAttributes(Online::NameValueMap *attributeMap); // 0x00589C90
    virtual XMLParser3000::XMLNodeBuilder *StartChildElement(const wchar_t *name,
                                                             Online::NameValueMap *attributeMap); // 0x005892C0
    virtual bool EndChildElement(const wchar_t *name, XMLParser3000::XMLNodeBuilder *child,
                                 bool *done);       // 0x00588490
    virtual void EndElement(const wchar_t *unused); // 0x005885B0

    bool ReadNode(Gff4::StructReader *reader); // 0x00588A60

    Morph::NodeInfo nodeInfo;                        // +0x10
    ECBase::ECString morphName;                      // +0x34
    ECBase::ECDynArray<StreamDataXMLBuilder *> list; // +0x50
    Graphics::GraphicsDriver *owner;                 // +0x60
    bool flag64;                                     // +0x64
};

} // namespace GraphicsStructures
