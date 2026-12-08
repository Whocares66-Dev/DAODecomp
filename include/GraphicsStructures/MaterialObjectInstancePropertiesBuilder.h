#pragma once
#include <stddef.h>
#include <wchar.h>
#include <hash_map>
#include "Graphics/MaterialObjectBuilderXML2.h"
#include "XMLParser3000/XMLNodeBuilder.h"
namespace Graphics { class MaterialObject; }
namespace Graphics { class GraphicsDriver; }

namespace GraphicsStructures
{

class MaterialObjectInstancePropertiesBuilder : public XMLParser3000::XMLNodeBuilder
{
  public:
    MaterialObjectInstancePropertiesBuilder(Graphics::GraphicsDriver *makeMaterialObject); // 0x00587C30
    virtual ~MaterialObjectInstancePropertiesBuilder();                // 0x00587E30
    virtual void ReadAttributes(XMLParser2::XMLAttributes *attributeMap);                   // 0x00587CD0
    virtual void *StartChildElement(const wchar_t *name,
                                    XMLParser2::XMLAttributes *attributeMap); // 0x005882D0
    virtual bool EndChildElement(const wchar_t *, XMLParser3000::XMLNodeBuilder *, bool *);
    virtual void EndElement(const wchar_t *name); // 0x00587CF0

    Graphics::MaterialObject * materialObject;                          // +0x10
    int pad14[3];                                // +0x14
    Graphics::MaterialObjectBuilderXML2 builder; // +0x20 (size 0xF0)
};

typedef char MaterialObjectInstancePropertiesBuilder_off_builder
    [offsetof(MaterialObjectInstancePropertiesBuilder, builder) == 0x20 ? 1 : -1];
typedef char
    MaterialObjectInstancePropertiesBuilder_size[sizeof(MaterialObjectInstancePropertiesBuilder) == 0x110 ? 1 : -1];

} // namespace GraphicsStructures
