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
    bool RemoveChild(TiXmlNode *removeThis);
};

// FUNCTION: 0x004B5480
bool TiXmlNode::RemoveChild(TiXmlNode *removeThis)
{
    if (removeThis->parent != this)
    {
        return false;
    }
    if (removeThis->next)
    {
        removeThis->next->prev = removeThis->prev;
    }
    else
    {
        lastChild = removeThis->prev;
    }
    if (removeThis->prev)
    {
        removeThis->prev->next = removeThis->next;
    }
    else
    {
        firstChild = removeThis->next;
    }
    delete removeThis;
    return true;
}
