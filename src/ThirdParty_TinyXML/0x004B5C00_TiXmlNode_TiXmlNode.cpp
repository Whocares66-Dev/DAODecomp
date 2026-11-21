#include "TiXmlString.h"  // verified class header (tools/adopt.py)


class TiXmlBase {
public:
  int unk4[3];
  TiXmlBase() {
    unk4[1] = -1;
    unk4[0] = -1;
    unk4[2] = 0;
  }
};

class TiXmlNode : public TiXmlBase {
public:
  virtual ~TiXmlNode() {}
  TiXmlNode* parent;
  int unk14;
  TiXmlNode* firstChild;
  TiXmlNode* lastChild;
  char* valueRep;
  TiXmlNode* prev;
  TiXmlNode* next;
  TiXmlNode(int type);
};

// FUNCTION: 0x004B5C00
TiXmlNode::TiXmlNode(int type) {
  valueRep = (char*)TiXmlString::nullrep_;
  parent = 0;
  unk14 = type;
  firstChild = 0;
  lastChild = 0;
  prev = 0;
  next = 0;
}
