#pragma once
#include <wchar.h>
#include <hash_map>
namespace Graphics { class MaterialObject; class MaterialObjectBuilderXML2 { public: MaterialObjectBuilderXML2(void*, void*); virtual ~MaterialObjectBuilderXML2(); virtual void StartElement(const wchar_t*, const wchar_t**); virtual void unk8(const wchar_t*); int pad[7]; }; }
#include "XMLParser3000/XMLNodeBuilder.h"
namespace GraphicsStructures { class MaterialObjectInstancePropertiesBuilder : public XMLParser3000::XMLNodeBuilder { public: MaterialObjectInstancePropertiesBuilder(void*); virtual ~MaterialObjectInstancePropertiesBuilder(); virtual void ReadAttributes(void*); virtual void* StartChildElement(const wchar_t*, void*); virtual bool EndChildElement(const wchar_t*, void*, bool*); virtual void EndElement(const wchar_t*); int pad[4]; Graphics::MaterialObjectBuilderXML2 builder; char tail[208]; }; }

