#pragma once
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/IBuilder.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"

namespace XMLParser2
{
class IXMLParser;
}

namespace Graphics
{
class Material;
class MaterialBuilderTemp;
class MaterialParamSetTemp;

// Builds a Material from its XML: StartElement pushes a builder element
// (MaterialTemp, MaterialSemanticTemp, ...) for each tag, EndElement builds it
// and hands the result to its parent. 0x3C bytes: constructors 0x0050C670 and
// 0x0050C740; StartElement 0x0050D090, EndElement 0x0050C7E0, TakeResult
// 0x0050CF00, FindParamSet 0x0050B510.
class MaterialBuilderXML2 : public XMLParser2::IBuilder
{
  public:
    MaterialBuilderXML2(XMLParser2::IXMLParser *parser);
    virtual ~MaterialBuilderXML2();
    virtual void StartElement(const wchar_t *name, const wchar_t **attrs);
    virtual void EndElement(const wchar_t *name);
    virtual void CharacterData(const wchar_t *text,
                               int count);                           // slot 3: the folded empty 0x00738C90
    virtual Multithreading::SynchSafePointer<Material> TakeResult(); // slot 4
    MaterialParamSetTemp *FindParamSet(const wchar_t *name);

    Multithreading::SynchSafePointer<Material> material;  // +0x04
    bool built;                                           // +0x0C
    ECBase::ECDynArray<MaterialBuilderTemp *> stack;      // +0x10, the open elements
    bool reuseMaterial;                                   // +0x20, build into `material` instead of a new one
    XML_Parser parser;                                    // +0x24
    bool inMeta;                                          // +0x28
    ECBase::ECDynArray<MaterialParamSetTemp *> paramSets; // +0x2C
};
} // namespace Graphics
