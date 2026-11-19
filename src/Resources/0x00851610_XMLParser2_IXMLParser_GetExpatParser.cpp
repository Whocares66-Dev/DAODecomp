namespace XMLParser2 {
class IXMLParser {
public:
    char pad0[0x4];
    int* unk4;
    int GetExpatParser();
};
}
// FUNCTION: 0x00851610
int XMLParser2::IXMLParser::GetExpatParser()
{
    return unk4[0];
}
