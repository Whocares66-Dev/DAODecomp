#include <stdio.h>
#include "NXU/TiXmlString.h"  // verified class header (tools/adopt.py)
namespace NXU {
class TiXmlBase { public: static void PutString(const TiXmlString&, TiXmlString*); };
void nxu_fprintf(FILE*, const char*, ...);
class TiXmlText : public TiXmlBase {
public:
    char pad0[0x20];
    TiXmlString value;
    char pad1[8];
    bool cdata;
    void Print(FILE* cfile, int depth) const;
};
}
// FUNCTION: 0x008D6C80
void NXU::TiXmlText::Print(FILE* cfile, int depth) const {
    if (cdata) {
        nxu_fprintf(cfile, "\n");
        for (int i = 0; i < depth; ++i) nxu_fprintf(cfile, "\t\t");
        nxu_fprintf(cfile, "<![CDATA[");
        nxu_fprintf(cfile, "%s", value.data());
        nxu_fprintf(cfile, "]]>\n");
    } else {
        TiXmlString buffer;
        TiXmlBase::PutString(value, &buffer);
        nxu_fprintf(cfile, "%s", buffer.data());
    }
}
