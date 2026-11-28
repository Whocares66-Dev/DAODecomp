// Candidate for 0x00851A40 XMLParser2::ExpatParser::~ExpatParser.

void __cdecl XML_ParserFree(void *parser);

namespace std
{
template <class T> struct vector
{
    void _Tidy() throw();
    void resize(unsigned int newSize);
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std

namespace XMLParser2
{
class ExpatParser
{
  public:
    void *parser;
    std::vector<unsigned int> unk4;
    static unsigned char s_active;
    ~ExpatParser();
};
} // namespace XMLParser2

// FUNCTION: 0x00851A40
XMLParser2::ExpatParser::~ExpatParser()
{
    XML_ParserFree(parser);
    unk4.resize(0);
    s_active = 0;
}
