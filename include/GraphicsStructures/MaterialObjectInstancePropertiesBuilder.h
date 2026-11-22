#pragma once
#include <wchar.h>
#include <hash_map>
namespace Graphics { class MaterialObject; class MaterialObjectBuilderXML2 { public: MaterialObjectBuilderXML2(void*, void*); virtual ~MaterialObjectBuilderXML2(); virtual void StartElement(const wchar_t*, const wchar_t**); virtual void unk8(const wchar_t*); int pad[7]; }; }
namespace XMLParser3000 { class XMLNodeBuilder { public: XMLNodeBuilder(); virtual ~XMLNodeBuilder(); virtual void ReadAttributes(void*); virtual XMLNodeBuilder* StartChildElement(const wchar_t*, void*); virtual bool EndChildElement(void*, void*, unsigned char*); virtual void AppendText(void*, int); virtual void EndElement(const wchar_t*); int pad[7]; }; }
namespace GraphicsStructures { class MaterialObjectInstancePropertiesBuilder : public XMLParser3000::XMLNodeBuilder { public: MaterialObjectInstancePropertiesBuilder(void*); virtual ~MaterialObjectInstancePropertiesBuilder(); virtual void ReadAttributes(void*); virtual MaterialObjectInstancePropertiesBuilder* StartChildElement(const wchar_t*, void*); virtual bool EndChildElement(void*, void*, unsigned char*); virtual void EndElement(const wchar_t*); Graphics::MaterialObjectBuilderXML2 builder; char tail[208]; }; }

