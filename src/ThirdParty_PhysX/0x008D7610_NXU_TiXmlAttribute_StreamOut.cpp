#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
namespace NXU {
extern unsigned DAT_00b39a60;
static __forceinline unsigned Find(const TiXmlString& text, char ch) {
    if (text.length() > 0) {
        const char* p = text.data();
        while (*p) {
            if (*p == ch) return p - text.data();
            ++p;
        }
    }
    return DAT_00b39a60;
}
class TiXmlBase {
public:
    static void PutString(const TiXmlString&, TiXmlString&);
    char pad[0x14];
};
class TiXmlAttribute : public TiXmlBase {
public:
    TiXmlString name, value;
    void StreamOut(TiXmlString* out);
};
}
// FUNCTION: 0x008D7610
void NXU::TiXmlAttribute::StreamOut(TiXmlString* out)
{
    if (Find(value, '"') != DAT_00b39a60) {
        PutString(name, *out);
        out->append("=", 1);
        out->append("'", 1);
        PutString(value, *out);
        out->append("'", 1);
    } else {
        PutString(name, *out);
        out->append("=", 1);
        out->append("\"", 1);
        PutString(value, *out);
        out->append("\"", 1);
    }
}
