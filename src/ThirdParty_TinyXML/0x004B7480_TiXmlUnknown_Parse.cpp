// Candidate for 0x008DE750 NXU::TiXmlUnknown::Parse.

extern char DAT_00ADFF52[];

namespace NXU {

typedef int TiXmlEncoding;

struct TiXmlCursor {
    int row;
    int col;
};

class TiXmlString {
public:
    int pad[3];
    void assign(const char* s, unsigned int n);
    void append(const char* s, unsigned int n);
};

class TiXmlDocument {
public:
    void SetError(int err, const char* p, void* data, TiXmlEncoding enc);
};

class TiXmlParsingData {
public:
    TiXmlCursor cursor;
    void Stamp(const char* p, TiXmlEncoding enc);
};

__declspec(noinline) void TiXmlParsingData::Stamp(const char* p, TiXmlEncoding enc) {
    cursor.row = enc;
    cursor.col = (int)p;
}

class TiXmlBase {
public:
    virtual void vf0();
    TiXmlCursor location;
    static const char* SkipWhiteSpace(const char* p, TiXmlEncoding enc);
};

class TiXmlNode : public TiXmlBase {
public:
    TiXmlDocument* GetDocument();
};

class TiXmlUnknown : public TiXmlNode {
public:
    char pad1[0x14];
    TiXmlString value;
    const char* Parse(const char* p, TiXmlParsingData* data, TiXmlEncoding encoding);
};

}

// FUNCTION: 0x004B7480
const char* NXU::TiXmlUnknown::Parse(const char* p, NXU::TiXmlParsingData* data, NXU::TiXmlEncoding encoding)
{
    NXU::TiXmlDocument* doc = GetDocument();
    p = SkipWhiteSpace(p, encoding);
    if (data) {
        data->Stamp(p, encoding);
        location = data->cursor;
    }
    if (!p || !*p || *p != '<') {
        if (doc) doc->SetError(10, p, data, encoding);
        return 0;
    }
    p++;
    value.assign(DAT_00ADFF52, 0);
    while (p) {
        if (*p == 0) goto e4;
        if (*p == '>') goto e5;
        char c = *p;
        value.append(&c, 1);
        p++;
    }
    if (doc) doc->SetError(10, 0, 0, encoding);
e4:
    if (*p == '>') return p + 1;
    return p;
e5:
    return p + 1;
}
