// Candidate for 0x008DF800 NXU::TiXmlText::Parse.
#include <string.h>

void __cdecl operator_delete(void* p);
extern char DAT_00C3EC58;

namespace NXU {
typedef int TiXmlEncoding;
class TiXmlDocument;
class TiXmlParsingData;
class TiXmlString;

class TiXmlString {
public:
    char* rep;
    TiXmlString() { rep = &DAT_00C3EC58; }
    ~TiXmlString() {
        if (rep != &DAT_00C3EC58) {
            operator_delete(rep);
        }
    }
    TiXmlString& assign(const char* str, unsigned len);
    TiXmlString& append(const char* str, unsigned len);
};

class TiXmlParsingData {
public:
    void Stamp(const char* p, TiXmlEncoding encoding);
    int curRow;
    int curCol;
};

class TiXmlBase {
public:
    static bool StringEqual(const char* p, const char* tag, bool ignoreCase, TiXmlEncoding encoding);
    static const char* ReadText(const char* in, TiXmlString* text, bool ignoreWhiteSpace,
                                const char* endTag, bool ignoreCase, TiXmlEncoding encoding);
    char pad0[4];
    int locRow;
    int locCol;
};

class TiXmlDocument {
public:
    void SetError(int err, const char* errorLocation, TiXmlParsingData* prevData, TiXmlEncoding encoding);
};

class TiXmlNode : public TiXmlBase {
public:
    TiXmlDocument* GetDocument();
};

class TiXmlText : public TiXmlNode {
public:
    const char* Parse(const char* p, TiXmlParsingData* data, TiXmlEncoding encoding);
    char pad1[0x14];
    TiXmlString value;
    char pad2[8];
    bool cdata;
};

}

// FUNCTION: 0x008DF800
const char* NXU::TiXmlText::Parse(const char* p, TiXmlParsingData* data, TiXmlEncoding encoding)
{
    value.assign("", 0);
    TiXmlDocument* document = GetDocument();
    if (data != 0) {
        data->Stamp(p, encoding);
        locRow = data->curRow;
        locCol = data->curCol;
    }
    if (!cdata && !StringEqual(p, "<![CDATA[", false, encoding)) {
        const char* r = ReadText(p, &value, true, "<", false, encoding);
        if (r != 0) {
            return r - 1;
        }
    } else {
        cdata = true;
        if (!StringEqual(p, "<![CDATA[", false, encoding)) {
            document->SetError(0xf, p, data, encoding);
        } else {
            const char* tag = "<![CDATA[";
            p += strlen(tag);
            while (p != 0 && *p != 0 && !StringEqual(p, "]]>", false, encoding)) {
                char c = *p;
                value.append(&c, 1);
                p++;
            }
            TiXmlString tmp;
            p = ReadText(p, &tmp, false, "]]>", false, encoding);
            return p;
        }
    }
    return 0;
}
