// Candidate for 0x004B55B0 TiXmlNode::FirstChildElement.

class TiXmlDocument;
class TiXmlElement;

class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void Print(void *cfile, int depth) const;
    virtual const char *Parse(const char *p, void *data, int encoding);
    virtual const TiXmlDocument *ToDocument() const;
    virtual TiXmlDocument *ToDocument();
    virtual TiXmlElement *ToElement();
    virtual const TiXmlElement *ToElement() const;

    TiXmlNode *FirstChild(const char *value);
    TiXmlNode *NextSibling(const char *value);
    TiXmlElement *FirstChildElement(const char *value);

    char pad[0x24];
};

// FUNCTION: 0x004B55B0
TiXmlElement *TiXmlNode::FirstChildElement(const char *value)
{
    TiXmlNode *node;
    for (node = FirstChild(value); node; node = node->NextSibling(value))
    {
        if (node->ToElement())
            return node->ToElement();
    }
    return 0;
}
