#include <vector>
#include "Resources.h"
#include "GUI/CharGenMorphConfig.h"
#include "ECBase/ECString.h"



struct XMLParserBase { virtual void vf0(); virtual void Parse(); virtual void* GetParser(); };
namespace XMLParser2 {
    XMLParserBase* __cdecl CreateXMLParser(void* buffer, unsigned int length);
    void __cdecl DestroyXMLParser(XMLParserBase* parser);
}
void __cdecl XML_SetUserData(void* parser, void* userData);
void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);
extern int DAT_00AF046C;

namespace GUI {

struct CharGenMorphUserData {
    void* parser;
    CharGenMorphConfig* config;
};
}

static __forceinline void EnsureOne(std::vector<ECBase::ECString>& v)
{
    if (v.size() == 0) {
        v.push_back(L"");
    }
}

// FUNCTION: 0x00802290
bool GUI::CharGenMorphConfig::Load(void* resourceName)
{
    bool result = false;
    Resources res = Resources::Find(resourceName, DAT_00AF046C);
    if (res.resource != 0) {
        XMLParserBase* p = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        void* xp = p->GetParser();
        CharGenMorphUserData ud;
        ud.parser = xp;
        ud.config = this;
        XML_SetUserData(xp, &ud);
        XML_SetElementHandler(xp, (void*)StartElementCallback, (void*)EndElementCallback);
        p->Parse();
        XMLParser2::DestroyXMLParser(p);
        result = ptrs0.size() == 0;
    }
    for (int i = 0; i < 6; i++) {
        EnsureOne(headPresets[i]);
        EnsureOne(list70[i]);
        if (listD0[i].size() != list70[i].size())
            listD0[i].resize(list70[i].size(), 0);
    }
    EnsureOne(hairColors);
    EnsureOne(skinTones);
    EnsureOne(eyeColors);
    EnsureOne(eyeShadowColors);
    EnsureOne(blushColors);
    EnsureOne(lipColors);
    EnsureOne(eyebrowColors);
    EnsureOne(beardColors);
    EnsureOne(tattoos);
    EnsureOne(tattooColors);
    EnsureOne(skinComplexions);
    return result;
}
