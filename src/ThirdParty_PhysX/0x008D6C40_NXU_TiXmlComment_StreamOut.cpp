#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)
namespace NXU
{

class TiXmlBase
{
  public:
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
};
class TiXmlNode : public TiXmlBase
{
  public:
    char pad0[0x20 - 4];
    char *value;
};
class TiXmlComment : public TiXmlNode
{
  public:
    virtual ~TiXmlComment();
    virtual void Print();
    virtual void Parse();
    virtual void StreamOut(TiXmlString *);
};
} // namespace NXU
// FUNCTION: 0x008D6C40
void NXU::TiXmlComment::StreamOut(NXU::TiXmlString *out)
{
    out->append("<!--", 4);
    out->append(this->value + 8, *(unsigned *)this->value);
    out->append("-->", 3);
}
