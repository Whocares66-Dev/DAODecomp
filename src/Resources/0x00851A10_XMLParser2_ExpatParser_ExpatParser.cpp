void* __cdecl XML_ParserCreate_MM(void* encoding, void* memsuite, void* nameSep);

namespace std {
template<class T> struct vector {
    vector(unsigned int n);
};
}

namespace XMLParser2 {
class ExpatParser {
public:
    void* parser;
    std::vector<unsigned int> unk4;
    static void* s_memorySuite2[3];
    static unsigned char s_active;
    ExpatParser();
};
}

// FUNCTION: 0x00851A10
XMLParser2::ExpatParser::ExpatParser() : unk4(0) {
    parser = XML_ParserCreate_MM(0, &s_memorySuite2, 0);
    s_active = 1;
}
