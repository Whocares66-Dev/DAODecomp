#pragma once
#include <stddef.h>
#include <wchar.h>
#include <hash_map>
#include "Graphics/MaterialObjectBuilderXML2.h"
#include "XMLParser3000/XMLNodeBuilder.h"

#include "Online/NameValueMap.h"
namespace Graphics
{
class MaterialObject;
}
namespace Graphics
{
class GraphicsDriver;
}

namespace GraphicsStructures
{

class MaterialObjectInstancePropertiesBuilder : public XMLParser3000::XMLNodeBuilder
{
  public:
    MaterialObjectInstancePropertiesBuilder(Graphics::GraphicsDriver *makeMaterialObject); // 0x00587C30
    virtual ~MaterialObjectInstancePropertiesBuilder();                                    // 0x00587E30
    virtual void ReadAttributes(Online::NameValueMap *attributeMap);                       // 0x00587CD0
    virtual XMLParser3000::XMLNodeBuilder *StartChildElement(const wchar_t *name,
                                                             Online::NameValueMap *attributeMap); // 0x005882D0
    virtual bool EndChildElement(const wchar_t *, XMLParser3000::XMLNodeBuilder *, bool *);
    virtual void EndElement(const wchar_t *name); // 0x00587CF0

    Graphics::MaterialObject *materialObject;    // +0x10
    int pad14[3];                                // +0x14
    Graphics::MaterialObjectBuilderXML2 builder; // +0x20 (size 0xF0)
};

} // namespace GraphicsStructures
