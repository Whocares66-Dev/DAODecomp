struct XML_ParserStruct {
  int pad[15];
  void *characterDataHandler;
};

// FUNCTION: 0x008528F0
void __cdecl XML_SetCharacterDataHandler(XML_ParserStruct *parser,
                                         void *handler) {
  parser->characterDataHandler = handler;
}
