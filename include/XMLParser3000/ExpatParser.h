#pragma once
#include "XMLParser2/ExpatApi.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>

namespace XMLParser3000
{
class XMLNodeBuilder;

class ExpatParser
{
  public:
    // This parser dispatches XMLNodeBuilder's virtual methods. The Expat parser
    // used by XMLParser2::XMLParser has a separate four-byte layout.
    ExpatParser();  // 0x00851A10
    ~ExpatParser(); // 0x00851A40
    bool Parse(const char *buffer, int length,
               XMLNodeBuilder *rootBuilder);                       // 0x00851CE0
    void CharacterData(const wchar_t *text, int len);              // 0x00851830
    void EndElement(const wchar_t *name);                          // 0x00851850
    void StartElement(const wchar_t *name, const wchar_t **attrs); // 0x00851AB0
    static void XMLCALL StartElementHandler(void *userData, const XML_Char *name,
                                            const XML_Char **attrs); // 0x00851CC0
    static void XMLCALL EndElementHandler(void *userData,
                                          const XML_Char *name); // 0x008519F0
    static void XMLCALL CharacterDataHandler(void *userData, const XML_Char *s,
                                             int len); // 0x008519D0

    static XML_Memory_Handling_Suite s_memorySuite2;
    static unsigned char s_active;

    XML_Parser parser;                                 // +0x0
    ECBase::ECDynArray<XMLNodeBuilder *> builderStack; // +0x4
};
} // namespace XMLParser3000
