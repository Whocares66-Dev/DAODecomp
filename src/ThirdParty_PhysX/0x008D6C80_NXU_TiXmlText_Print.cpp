#include <stdio.h>
extern int DAT_00c3ec58;
namespace NXU {
class TiXmlString {
public:
    char* rep;
    TiXmlString() : rep((char*)&DAT_00c3ec58) {}
    ~TiXmlString() { if (rep != (char*)&DAT_00c3ec58) delete rep; }
    const char* c_str() const { return rep + 8; }
};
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
        nxu_fprintf(cfile, "%s", value.c_str());
        nxu_fprintf(cfile, "]]>\n");
    } else {
        TiXmlString buffer;
        TiXmlBase::PutString(value, &buffer);
        nxu_fprintf(cfile, "%s", buffer.c_str());
    }
}
