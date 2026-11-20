class TiXmlString {
public:
    char* rep_;
    TiXmlString& assign(const char* str, unsigned int len);
};
class TiXmlNode {
public:
    virtual ~TiXmlNode();
    int unk4[2];
    int unk0C;
    TiXmlNode* parent;
    int unk14;
    TiXmlNode* firstChild;
    TiXmlNode* lastChild;
    TiXmlString value;
    TiXmlNode* prev;
    TiXmlNode* next;
    void CopyTo(TiXmlNode* target);
};
class TiXmlElement : public TiXmlNode {
public:
    TiXmlString unk2C;
    TiXmlString unk30;
    TiXmlString unk34;
    void CopyTo(TiXmlElement* target);
};

// FUNCTION: 0x004B69E0
void TiXmlElement::CopyTo(TiXmlElement* target) {
    TiXmlNode::CopyTo(target);
    target->unk2C.assign(unk2C.rep_ + 8, *(unsigned int*)unk2C.rep_);
    target->unk30.assign(unk30.rep_ + 8, *(unsigned int*)unk30.rep_);
    target->unk34.assign(unk34.rep_ + 8, *(unsigned int*)unk34.rep_);
}
