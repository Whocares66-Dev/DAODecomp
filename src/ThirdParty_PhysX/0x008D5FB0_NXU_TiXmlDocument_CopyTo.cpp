#include <string.h>
#pragma intrinsic(strlen)
namespace NXU {
class TiXmlString {
public:
    TiXmlString& assign(const char*, unsigned);
    const char* c_str() const { return (const char*)rep_ + 8; }
    void* rep_;
};
class TiXmlNode {
public:
    virtual ~TiXmlNode();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual TiXmlNode* Clone();
    void CopyTo(TiXmlNode*) const;
    void LinkEndChild(TiXmlNode*);
    char pad04[0x14];
    TiXmlNode* firstChild;
    char pad1C[0xC];
    TiXmlNode* nextSibling;
};
class TiXmlDocument : public TiXmlNode {
public:
    void CopyTo(TiXmlDocument*) const;
    bool error;
    char pad2D[3];
    int errorId;
    TiXmlString errorDesc;
};
}
// FUNCTION: 0x008D5FB0
void NXU::TiXmlDocument::CopyTo(TiXmlDocument* target) const {
    TiXmlNode::CopyTo(target);
    target->error = error;
    const char* s = errorDesc.c_str();
    target->errorDesc.assign(s, (unsigned)strlen(s));
    for (TiXmlNode* node = firstChild; node; node = node->nextSibling)
        target->LinkEndChild(node->Clone());
}
