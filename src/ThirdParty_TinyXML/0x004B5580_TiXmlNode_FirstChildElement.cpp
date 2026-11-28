// Candidate for 0x004B5580 TiXmlNode::FirstChildElement.

class TiXmlElement;

class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual TiXmlElement *ToElement();
    int pad0[5];
    TiXmlNode *firstChild;
    int pad1[3];
    TiXmlNode *nextSibling;

    TiXmlElement *FirstChildElement();
};

// FUNCTION: 0x004B5580
TiXmlElement *TiXmlNode::FirstChildElement()
{
    TiXmlNode *node = firstChild;
    while (node)
    {
        if (node->ToElement())
        {
            return node->ToElement();
        }
        node = node->nextSibling;
    }
    return 0;
}
