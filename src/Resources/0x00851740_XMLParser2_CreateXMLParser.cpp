void* operator_new(unsigned int size);

namespace XMLParser2 {
class XMLParser {
public:
    XMLParser(void* buffer, unsigned int length);
private:
    int pad0[4];
};
}

// FUNCTION: 0x00851740
void* __cdecl XMLParser2_CreateXMLParser(void* buffer, unsigned int length)
{
    return new XMLParser2::XMLParser(buffer, length);
}
