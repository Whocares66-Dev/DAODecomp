#pragma once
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
    static void __cdecl StartElementHandler(void *userData, const wchar_t *name,
                                            const wchar_t **attrs); // 0x00851CC0
    static void __cdecl EndElementHandler(XMLParser3000::ExpatParser *userData,
                                          const wchar_t *name); // 0x008519F0
    static void __cdecl CharacterDataHandler(void *userData, const wchar_t *s,
                                             int len); // 0x008519D0

    static void *s_memorySuite2[3];
    static unsigned char s_active;

    void *parser;                                      // +0x0
    ECBase::ECDynArray<XMLNodeBuilder *> builderStack; // +0x4
};
} // namespace XMLParser3000

typedef char
    XMLParser3000_ExpatParser_builderStack_at_0x4[offsetof(XMLParser3000::ExpatParser, builderStack) == 0x4 ? 1 : -1];
typedef char XMLParser3000_ExpatParser_size_0x14[sizeof(XMLParser3000::ExpatParser) == 0x14 ? 1 : -1];
