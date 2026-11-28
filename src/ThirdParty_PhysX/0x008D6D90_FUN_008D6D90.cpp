#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)
namespace NXU
{
class TiXmlNode
{
  public:
    int pad[11];
    void CopyTo(TiXmlNode *target) const;
};

class TiXmlDeclaration : public TiXmlNode
{
  public:
    TiXmlString version;
    TiXmlString encoding;
    TiXmlString standalone;
    void CopyTo(TiXmlDeclaration *target) const;
};
} // namespace NXU

// FUNCTION: 0x008D6D90
void NXU::TiXmlDeclaration::CopyTo(NXU::TiXmlDeclaration *target) const
{
    NXU::TiXmlNode::CopyTo(target);
    target->version.assign(version.data(), version.length());
    target->encoding.assign(encoding.data(), encoding.length());
    target->standalone.assign(standalone.data(), standalone.length());
}
