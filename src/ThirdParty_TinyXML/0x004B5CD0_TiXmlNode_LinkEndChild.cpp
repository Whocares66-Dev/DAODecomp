class TiXmlDocument;

class TiXmlNode
{
  public:
    virtual ~TiXmlNode()
    {
    }
    int unk4[3];
    TiXmlNode *parent;
    int unk14;
    TiXmlNode *firstChild;
    TiXmlNode *lastChild;
    int unk20;
    TiXmlNode *prev;
    TiXmlNode *next;
    TiXmlDocument *GetDocument();
    TiXmlNode *LinkEndChild(TiXmlNode *node);
};

class TiXmlDocument
{
  public:
    void SetError(int err, const char *loc, void *prevData, int enc);
};

// FUNCTION: 0x004B5CD0
TiXmlNode *TiXmlNode::LinkEndChild(TiXmlNode *node)
{
    if (node->unk14 == 0)
    {
        delete node;
        if (GetDocument())
        {
            GetDocument()->SetError(0x10, 0, 0, 0);
        }
        return 0;
    }
    node->parent = this;
    node->prev = lastChild;
    node->next = 0;
    if (lastChild)
    {
        lastChild->next = node;
    }
    else
    {
        firstChild = node;
    }
    lastChild = node;
    return node;
}
