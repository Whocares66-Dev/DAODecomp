class TiXmlDocument;

class TiXmlNode
{
  public:
    virtual ~TiXmlNode()
    {
    }
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    int unk4[3];
    TiXmlNode *parent;
    TiXmlDocument *GetDocument();
};

// FUNCTION: 0x008D5F80
TiXmlDocument *TiXmlNode::GetDocument()
{
    TiXmlNode *node = this;
    while (node)
    {
        if (node->vf18() != 0)
        {
            return (TiXmlDocument *)node->vf18();
        }
        node = node->parent;
    }
    return 0;
}
