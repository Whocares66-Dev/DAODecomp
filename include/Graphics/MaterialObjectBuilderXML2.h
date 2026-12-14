#pragma once
#include "XMLParser2/ExpatApi.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include "XMLParser2/IBuilder.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/XMLBuilderBase.h"
namespace Graphics
{
class GraphicsDriver;
}

namespace Graphics
{
class MaterialObject;

class MaterialObjectBuilderXML2 : public XMLParser2::IBuilder
{
  public:
    virtual ~MaterialObjectBuilderXML2(); // 0x00507C30
    virtual void StartElement(const wchar_t *name,
                              const wchar_t **attrs); // 0x00507E00
    virtual void EndElement(const wchar_t *name);     // 0x005077F0
    virtual void CharacterData(const wchar_t *, int);
    virtual MaterialObject *TakeMaterialObject();                                                        // 0x00507700
    virtual void ReadAttributes(const wchar_t **);                                                       // 0x00508220
    MaterialObjectBuilderXML2(XMLParser2::IXMLParser *parser, Graphics::MaterialObject *materialObject); // 0x00507FE0
    MaterialObjectBuilderXML2(XMLParser2::IXMLParser *parser,
                              Graphics::GraphicsDriver *device); // 0x00508110

    MaterialObject *materialObject;                    // +04
    ECBase::ECDynArray<ECBase::ECString> elementStack; // +08
    bool hasObject;                                    // +18
    unsigned char pad19[3];
    Graphics::GraphicsDriver *driver; // +1C
    unsigned char hasName, hasResName, hasFloat, hasSoundType, hasVector, hasVectorArray, hasMatrix, externalObject,
        requiresId;
    unsigned char pad29[3];
    ECBase::ECString nameValue, resName, defaultSemantic; // +2C, +48, +64
    float matrix[16];                                     // +80
    ECBase::ECDynArray<Math::VectorUA4f> vectorArray;     // +C0
    Math::VectorUA4f vec;                                 // +D0
    float value;                                          // +E0
    int soundType;                                        // +E4
    XML_Parser parserHandle;                              // +E8
    unsigned char inMeta;                                 // +EC
};
} // namespace Graphics
