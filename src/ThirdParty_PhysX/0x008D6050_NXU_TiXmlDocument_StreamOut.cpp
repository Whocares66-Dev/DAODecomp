namespace NXU {
class TiXmlString;
class TiXmlNode {
public:
    virtual ~TiXmlNode();
    virtual void Print();
    virtual void Parse();
    virtual void StreamOut(TiXmlString* out);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1C();
    char pad0[0x24];
    TiXmlNode* nextSibling;
};
class TiXmlDocument {
public:
    void StreamOut(TiXmlString* out);
    char pad0[0x18];
    TiXmlNode* firstChild;
};
}
// FUNCTION: 0x008D6050
void NXU::TiXmlDocument::StreamOut(TiXmlString* out)
{
    for (TiXmlNode* node = firstChild; node; node = node->nextSibling) {
        node->StreamOut(out);
        if (node->vf1C()) break;
    }
}
