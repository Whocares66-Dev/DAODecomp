#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)
namespace NXU
{

class TiXmlNode
{
  public:
    char pad0[0x20];
};
class TiXmlUnknown : public TiXmlNode
{
  public:
    char *value;
    void StreamOut(TiXmlString *out);
};
} // namespace NXU
// FUNCTION: 0x008D6DE0
void NXU::TiXmlUnknown::StreamOut(NXU::TiXmlString *out)
{
    out->append("<", 1);
    out->append(this->value + 8, *(unsigned *)this->value);
    out->append(">", 1);
}
