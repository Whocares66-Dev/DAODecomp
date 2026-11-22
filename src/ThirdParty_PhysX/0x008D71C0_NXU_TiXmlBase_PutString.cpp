#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
namespace NXU {
class TiXmlBase {
public:
    static void PutString(const TiXmlString&, TiXmlString*);
    static void PutString(const TiXmlString&, TiXmlString&);
};
}
// FUNCTION: 0x008D71C0
void NXU::TiXmlBase::PutString(const TiXmlString& str, TiXmlString& out)
{
    TiXmlString tmp;
    PutString(str, &tmp);
    out.append(tmp.data(), tmp.length());
}
