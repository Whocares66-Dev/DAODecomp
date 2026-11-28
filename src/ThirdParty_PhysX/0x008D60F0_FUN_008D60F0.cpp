namespace NXU
{
class TiXmlNode
{
  public:
    void CopyTo(TiXmlNode *target) const;
};
class TiXmlText : public TiXmlNode
{
  public:
    char pad[0x2d - sizeof(TiXmlNode)];
    bool cdata;
    void CopyTo(TiXmlText *target) const;
};
} // namespace NXU

// Copies the base node state and the text node's CDATA flag.
// FUNCTION: 0x008D60F0
void NXU::TiXmlText::CopyTo(TiXmlText *target) const
{
    TiXmlNode::CopyTo(target);
    target->cdata = cdata;
}
