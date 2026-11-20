// best attempt, score 4 (0 = match), Claude Haiku 5.5: NAME: 0x004C3420 std::operator+ cannot be right as a free function because the call passes the left operand in ecx, the hidden result pointer and right operand on the stack, ret 8 (thiscall-shaped, LTCG-style); MSVC rejects __thiscall on a free function (C3865). Candidate uses a member wstring::operator+(const wchar_t*) const, which gives 0 bytes differing (score 4 = only the name check). Everything else matches: frame, /GS cookie, EH states; the key was Resources(std::wstring*, int) inline ctor calling Find(this,...), which gives state 0 before Find and 1 after; `if (ok == 1) goto done;` gives the cmp bl,1 form. Needs address-library keeper to decide the callee name.
#include <windows.h>

namespace std {
struct wstring {
    void* ptr;
    unsigned len;
    unsigned res;
    wchar_t buf[8];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring operator+(const wchar_t* b) const;
};
}

extern int DAT_00AF046C;

class Resource;

class Resources {
public:
    Resource* resource;
    Resources(std::wstring* name, int kind) { Find(this, name, kind); }
    ~Resources() { Release(); }
    int Size();
    void* Data();
    void Release();
    static void Find(Resources* out, std::wstring* name, int kind);
};

class XMLParserBase {
public:
    virtual void vf00();
    virtual bool vf04();
};

namespace XMLParser2 {
    XMLParserBase* __cdecl CreateXMLParser(void* buffer, unsigned int length);
    void __cdecl DestroyXMLParser(XMLParserBase* parser);
}

namespace Renderer {
class SQProgramBuilderXML2 {
public:
    int pad0[0xf];
    unsigned unk40;
    SQProgramBuilderXML2(void* parser, void* program);
    virtual ~SQProgramBuilderXML2();
};

class SubmissionQueueProgram {
public:
    int pad0[0x10];
    unsigned unk40;
    bool LoadXml(const std::wstring& name);
    void MakeDefault();
};
}

// FUNCTION: 0x0046CE90
bool Renderer::SubmissionQueueProgram::LoadXml(const std::wstring& name)
{
    bool ok = false;
    std::wstring path = name + L".sub.xml";
    Resources res(&path, DAT_00AF046C);
    if (res.resource != 0) {
        XMLParserBase* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        SQProgramBuilderXML2* builder = new SQProgramBuilderXML2(parser, this);
        ok = parser->vf04();
        if (ok == 1)
            ok = builder->unk40 == 0;
        XMLParser2::DestroyXMLParser(parser);
        if (builder)
            delete builder;
        if (ok == 1)
            goto done;
    }
    MakeDefault();
done:
    return ok;
}
