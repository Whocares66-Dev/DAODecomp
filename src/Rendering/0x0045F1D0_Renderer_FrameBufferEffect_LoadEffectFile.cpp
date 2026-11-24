// best attempt, score 4 (0 = match), Claude Haiku 5.5: NAME: 0x004C3420 std::operator+ cannot be right because the original calls it thiscall: ecx=name (the ECBase::ECString* this), pushes the literal then the hidden return pointer, ret 8. That is a member ECBase::ECString::operator+(const wchar_t*) returning by value, not a free function. Bytes: 0 differ; score 4 is only the name check (candidate uses member ECBase::ECString::operator+). Key fixes that got it there: Resources::Find returns Resources by value (state 1 stored after the call), FBEffectBuilderXML2 has 0x38 bytes (vptr + int pad[13]), ECBase::ECString stand-in has a wchar_t buf[8] array (triggers /GS cookie), Resources is 4 bytes.
#include <windows.h>
#include "Resources.h"  // verified class header (tools/adopt.py)


class XMLParserBase {
public:
    virtual ~XMLParserBase();
    virtual void Slot1();
};

class XMLParser2 {
public:
    static XMLParserBase* CreateXMLParser(void* buffer, unsigned int length);
    static void DestroyXMLParser(XMLParserBase* parser);
};

namespace Renderer {
class FBEffectBuilderXML2 {
public:
    FBEffectBuilderXML2(XMLParserBase* parser, void* out);
    virtual ~FBEffectBuilderXML2();
private:
    int pad[13];
};

class FrameBufferEffect {
public:
    static int LoadEffectFile(void* name, void* effects);
};
}



extern int DAT_00af046c;

struct StageRange {
    int pad;
    void** first;
    void** last;
};

// FUNCTION: 0x0045F1D0
int Renderer::FrameBufferEffect::LoadEffectFile(void* name, void* effects) {
    StageRange* range = (StageRange*)effects;
    Renderer::FBEffectBuilderXML2* builder = 0;
    int before = range->first == 0 ? 0 : (int)(range->last - range->first);
    ECBase::ECString path = ((ECBase::ECString*)name)->operator+(L".ffx.xml");
    Resources res = Resources::Find(&path, DAT_00af046c);
    if (res.resource != 0) {
        XMLParserBase* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        builder = new Renderer::FBEffectBuilderXML2(parser, effects);
        parser->Slot1();
        XMLParser2::DestroyXMLParser(parser);
        if (builder != 0) {
            delete builder;
        }
    }
    int after = range->first == 0 ? 0 : (int)(range->last - range->first);
    return after - before;
}
