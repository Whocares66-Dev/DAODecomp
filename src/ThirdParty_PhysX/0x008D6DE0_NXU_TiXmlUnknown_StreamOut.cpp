namespace NXU {
class TiXmlString {
public:
    TiXmlString& append(const char* str, unsigned len);
};
class TiXmlNode {
public:
    char pad0[0x20];
};
class TiXmlUnknown : public TiXmlNode {
public:
    char* value;
    void StreamOut(TiXmlString* out);
};
}
// FUNCTION: 0x008D6DE0
void NXU::TiXmlUnknown::StreamOut(NXU::TiXmlString* out)
{
    out->append("<", 1);
    out->append(this->value + 8, *(unsigned*)this->value);
    out->append(">", 1);
}
