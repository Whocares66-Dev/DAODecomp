#pragma once
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include "XMLParser2/IBuilder.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/XMLBuilderBase.h"

template <> inline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray()
{
}

template <> __declspec(nothrow) void std::vector<Math::Float4>::_Tidy();
template <> inline ECBase::ECDynArray<Math::Float4>::~ECDynArray()
{
}

namespace Graphics
{
class MaterialObject;

class MaterialObjectBuilderXML2 : public XMLParser2::IBuilder
{
  public:
    virtual ~MaterialObjectBuilderXML2(); // 0x00507C30
    virtual void StartElement(unsigned short *name,
                              unsigned short **attrs); // 0x00507E00
    virtual void EndElement(unsigned short *name);     // 0x005077F0
    virtual void CharacterData(const wchar_t *, int);
    virtual MaterialObject *TakeMaterialObject();                  // 0x00507700
    virtual void ReadAttributes(const wchar_t **);                 // 0x00508220
    MaterialObjectBuilderXML2(void *parser, void *materialObject); // 0x00507FE0
    MaterialObjectBuilderXML2(XMLParser2::IXMLParser *parser,
                              void *device); // 0x00508110

    MaterialObject *materialObject;           // +04
    ECBase::ECDynArray<ECBase::ECString> v08; // +08
    union {
        bool hasObject;
        unsigned char f18;
    }; // +18
    unsigned char pad19[3];
    void *device1c; // +1C
    unsigned char f20, f21, f22, f23, f24, f25, f26, f27, f28;
    unsigned char pad29[3];
    ECBase::ECString s2c, s48, s64;        // +2C, +48, +64
    float matrix[16];                      // +80
    ECBase::ECDynArray<Math::Float4> v0c0; // +C0
    float vec[4];                          // +D0
    float value;                           // +E0
    int fE4;                               // +E4
    void *parserHandle;                    // +E8
    unsigned char fEC;                     // +EC
};
} // namespace Graphics
