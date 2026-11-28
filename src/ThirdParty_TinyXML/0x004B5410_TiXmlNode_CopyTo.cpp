#include <string.h>
#include "TiXmlString.h" // verified class header (tools/adopt.py)
#pragma intrinsic(strlen)

// Candidate for 0x004B5410 TiXmlNode::CopyTo.

class TiXmlNode
{
  public:
    virtual ~TiXmlNode()
    {
    }
    int unk4[2];
    int unk0C;
    TiXmlNode *parent;
    int unk14;
    TiXmlNode *firstChild;
    TiXmlNode *lastChild;
    TiXmlString value;
    TiXmlNode *prev;
    TiXmlNode *next;
    void CopyTo(TiXmlNode *target);
};

// FUNCTION: 0x004B5410
void TiXmlNode::CopyTo(TiXmlNode *target)
{
    const char *p = value.rep_ + 8;
    target->value.assign(p, (unsigned)strlen(p));
    target->unk0C = unk0C;
}
