void *__cdecl XML_ParserCreate_MM(void *encoding, void *memsuite,
                                  void *nameSep);

namespace XMLParser2 {
class ExpatParser {
public:
  static void *s_memorySuite[3];
  void *parser;
  ExpatParser();
};
} // namespace XMLParser2

// FUNCTION: 0x008514F0
XMLParser2::ExpatParser::ExpatParser() {
  parser = XML_ParserCreate_MM(0, &s_memorySuite, 0);
}
