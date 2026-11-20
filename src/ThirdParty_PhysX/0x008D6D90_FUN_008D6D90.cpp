namespace NXU {
class TiXmlNode {
public:
    int pad[11];
    void CopyTo(TiXmlNode* target) const;
};

class TiXmlString {
    char* rep;
public:
    const char* c_str() const { return rep + 8; }
    unsigned length() const { return *reinterpret_cast<unsigned*>(rep); }
    TiXmlString& assign(const char* str, unsigned len);
};

class TiXmlDeclaration : public TiXmlNode {
public:
    TiXmlString version;
    TiXmlString encoding;
    TiXmlString standalone;
    void CopyTo(TiXmlDeclaration* target) const;
};
}

// FUNCTION: 0x008D6D90
void NXU::TiXmlDeclaration::CopyTo(NXU::TiXmlDeclaration* target) const {
    NXU::TiXmlNode::CopyTo(target);
    target->version.assign(version.c_str(), version.length());
    target->encoding.assign(encoding.c_str(), encoding.length());
    target->standalone.assign(standalone.c_str(), standalone.length());
}
