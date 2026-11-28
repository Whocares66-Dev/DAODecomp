#pragma once
#include "ECBase/ECDynArray.h"
#include "XMLParser2/IBuilder.h"
#include <stddef.h>

namespace XMLParser2
{
class ExpatParser
{
  public:
    // 0x008514F0, 0x00851A10 (nothrow: XMLParser::XMLParser 0x00851690 has no
    // unwind around placement new)
    ExpatParser() throw();
    // 0x00851510, 0x00851A40 (nothrow: XMLParser::~XMLParser 0x00851710 has no EH
    // frame)
    ~ExpatParser() throw();
    bool Parse(void *buffer, int length); // 0x00851520
    bool Parse(const char *buffer, int length,
               IBuilder *rootBuilder);                             // 0x00851CE0
    void CharacterData(const wchar_t *text, int len);              // 0x00851830
    void EndElement(const wchar_t *name);                          // 0x00851850
    void StartElement(const wchar_t *name, const wchar_t **attrs); // 0x00851AB0
    static void __cdecl StartElementHandler(void *userData, const wchar_t *name,
                                            const wchar_t **attrs); // 0x00851CC0
    static void __cdecl EndElementHandler(void *userData,
                                          const wchar_t *name); // 0x008519F0
    static void __cdecl CharacterDataHandler(void *userData, const wchar_t *s,
                                             int len); // 0x008519D0

    static void *s_memorySuite2[3];
    static unsigned char s_active;

    void *parser;                                // +0x0
    ECBase::ECDynArray<IBuilder *> builderStack; // +0x4
};
} // namespace XMLParser2

typedef char
    XMLParser2_ExpatParser_builderStack_at_0x4[offsetof(XMLParser2::ExpatParser, builderStack) == 0x4 ? 1 : -1];
typedef char XMLParser2_ExpatParser_size_0x14[sizeof(XMLParser2::ExpatParser) == 0x14 ? 1 : -1];
