class TiXmlDocument;

class TiXmlNode {
public:
  virtual ~TiXmlNode() {}
  int unk4[3];
  TiXmlNode* parent;
  int unk14;
  TiXmlNode* firstChild;
  TiXmlNode* lastChild;
  int unk20;
  TiXmlNode* prev;
  TiXmlNode* next;
  void LinkEndChild(TiXmlNode* node);
};

// FUNCTION: 0x008D5F50
void TiXmlNode::LinkEndChild(TiXmlNode* node) {
  node->parent = this;
  node->prev = lastChild;
  node->next = 0;
  if (lastChild) {
    lastChild->next = node;
  } else {
    firstChild = node;
  }
  lastChild = node;
}
