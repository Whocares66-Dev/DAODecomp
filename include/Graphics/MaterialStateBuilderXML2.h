#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <wchar.h>
#include <vector>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/IBuilder.h"
#include "XMLParser2/IXMLParser.h"
#include "XMLParser2/XMLBuilderBase.h"

namespace Graphics
{
class MaterialState;
class GraphicsDriver;

class MaterialStateBuilderXML2 : public XMLParser2::IBuilder
{
  public:
    virtual ~MaterialStateBuilderXML2(); // 0x0050E440
    virtual void StartElement(const wchar_t *name,
                              const wchar_t **attrs); // 0x0050EE50
    virtual void EndElement(const wchar_t *name);     // 0x0050E4F0
    virtual void CharacterData(const wchar_t *text, int count)
    {
    }
    virtual void ReadAttributes(const wchar_t **attrs);                  // 0x0050DDE0
    virtual Multithreading::SynchSafePointer<MaterialState> TakeResult(); // 0x0050EFB0
    MaterialStateBuilderXML2(XMLParser2::IXMLParser *parser, GraphicsDriver *device);                 // 0x0050ED30

    Multithreading::SynchSafePointer<MaterialState> synch; // +0x04
    ECBase::ECDynArray<ECBase::PoolString> lists;          // +0x0C
    unsigned char flag1C;                                  // +0x1C
    GraphicsDriver *deviceHandle;                                   // +0x20
    ECBase::ECString s24;                                  // +0x24
    ECBase::ECString s40;                                  // +0x40
    ECBase::ECString s5c;                                  // +0x5C
    ECBase::ECString s78;                                  // +0x78
    ECBase::ECString s94;                                  // +0x94
    int unkB0;                                             // +0xB0
    void *xmlParser;                                       // +0xB4
    unsigned char unkB8;                                   // +0xB8
};
} // namespace Graphics
