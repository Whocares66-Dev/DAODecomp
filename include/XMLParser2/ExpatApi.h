#pragma once
// The expat calls the engine's XML builders make (expat is third-party, linked
// into the exe: XML_ParserReset 0x00855CF0, XML_SetUserData 0x008528A0,
// XML_SetElementHandler 0x008528D0, XML_SetCharacterDataHandler 0x008528F0).
// The parser handle is expat's XML_Parser, held by the builders as void*.
extern "C" {
unsigned char __cdecl XML_ParserReset(void *parser,
                                      const unsigned short *encoding);
void __cdecl XML_SetUserData(void *parser, void *userData);
void __cdecl XML_SetElementHandler(void *parser, void *start, void *end);
void __cdecl XML_SetCharacterDataHandler(void *parser, void *handler);
}
