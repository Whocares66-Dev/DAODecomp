#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
namespace NXU {
class TiXmlBase { public: static void PutString(const TiXmlString&, TiXmlString&); };
class TiXmlDeclaration {
public:
    void StreamOut(TiXmlString* out);
    char pad[0x2c];
    TiXmlString version, encoding, standalone;
};
}
// FUNCTION: 0x008D7810
void NXU::TiXmlDeclaration::StreamOut(TiXmlString* out)
{
    out->append("<?xml\t", 6);
    if (version.length()) {
        out->append("version=\"", 9);
        TiXmlBase::PutString(version, *out);
        out->append("\" ", 2);
    }
    if (encoding.length()) {
        out->append("encoding=\"", 10);
        TiXmlBase::PutString(encoding, *out);
        out->append("\" ", 2);
    }
    if (standalone.length()) {
        out->append("standalone=\"", 12);
        TiXmlBase::PutString(standalone, *out);
        out->append("\" ", 2);
    }
    out->append("?>", 2);
}
