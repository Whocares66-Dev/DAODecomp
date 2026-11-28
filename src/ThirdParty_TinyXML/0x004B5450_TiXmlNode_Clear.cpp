class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    int unk4[3];
    TiXmlNode *parent;
    int unk14;
    TiXmlNode *firstChild;
    TiXmlNode *lastChild;
    int unk20;
    TiXmlNode *prev;
    TiXmlNode *next;
    void Clear();
};

// FUNCTION: 0x004B5450
void TiXmlNode::Clear()
{
    TiXmlNode *node = firstChild;
    if (node)
    {
        do
        {
            TiXmlNode *old = node;
            node = node->next;
            delete old;
        } while (node);
    }
    firstChild = 0;
    lastChild = 0;
}
