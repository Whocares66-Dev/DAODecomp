// Candidate for 0x004B55F0 TiXmlNode::NextSiblingElement.

class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void *ToElement();
    TiXmlNode *NextSibling(const char *value);
    void *NextSiblingElement(const char *value);
};

// FUNCTION: 0x004B55F0
void *TiXmlNode::NextSiblingElement(const char *value)
{
    TiXmlNode *node = NextSibling(value);
    while (node)
    {
        if (node->ToElement())
            return node->ToElement();
        node = node->NextSibling(value);
    }
    return 0;
}
