#include "TiXmlString.h"  // verified class header (tools/adopt.py)
void operator_delete(void* p);

inline TiXmlString::~TiXmlString() {
    if (rep_ != nullrep_) operator_delete(rep_);
}

class TiXmlBase {
public:
    virtual ~TiXmlBase() {}
    virtual void vf04() = 0;
    virtual const char* Parse(const char* text, void* prevData, int encoding) = 0;
};

class TiXmlNode : public TiXmlBase {
public:
    char pad0[0x0C];
    TiXmlNode* parent;      // +0x10
    int unk14;              // +0x14
    TiXmlNode* firstChild;  // +0x18
    TiXmlNode* lastChild;   // +0x1C
    TiXmlString value;      // +0x20
    TiXmlNode* prev;        // +0x24
    TiXmlNode* next;        // +0x28

    virtual ~TiXmlNode();
};

// FUNCTION: 0x004B5C40
TiXmlNode::~TiXmlNode()
{
    TiXmlNode* node = firstChild;
    while (node) {
        TiXmlNode* doomed = node;
        node = node->next;
        delete doomed;
    }
}

