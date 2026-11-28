class TiXmlNode
{
  public:
    void CopyTo(TiXmlNode *target) const;
};
class TiXmlText : public TiXmlNode
{
    int pad[11];
    bool cdata;

  public:
    void CopyTo(TiXmlText *target) const;
};

// FUNCTION: 0x004B5800
void TiXmlText::CopyTo(TiXmlText *target) const
{
    TiXmlNode::CopyTo(target);
    target->cdata = cdata;
}
