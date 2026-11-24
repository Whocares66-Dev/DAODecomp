#include "ECBase/ECString.h"
namespace std {

template<class T> class vector {
public:
    void push_back(const T& v);
    unsigned size() const { return first == 0 ? 0 : (last - first) / 0x1c; }
    int pad0;
    char* first;
    char* last;
    int pad3;
};
template<> class vector<void*> {
public:
    void resize(unsigned int count, void* value);
    unsigned size() const { return first == 0 ? 0 : (last - first) >> 2; }
    int pad0;
    char* first;
    char* last;
    int pad3;
};
}

struct Resources {
    static Resources __cdecl Find(void* name, int type);
    int Size();
    void* Data();
    ~Resources();
    void* ptr;
};

struct XMLParserBase { virtual void vf0(); virtual void Parse(); virtual void* GetParser(); };
namespace XMLParser2 {
    XMLParserBase* __cdecl CreateXMLParser(void* buffer, unsigned int length);
    void __cdecl DestroyXMLParser(XMLParserBase* parser);
}
void __cdecl XML_SetUserData(void* parser, void* userData);
void __cdecl XML_SetElementHandler(void* parser, void* start, void* end);
extern int DAT_00AF046C;

namespace GUI {
class CharGenMorphConfig {
public:
    bool Load(void* resourceName);
    static void __cdecl EndElementCallback(void* userData, void* name);
    static void __cdecl StartElementCallback(void* userData, const char* name, const char** atts);
    std::vector<void*> ptrs0;
    std::vector<ECBase::ECString> list10[6];
    std::vector<ECBase::ECString> list70[6];
    std::vector<void*> listD0[6];
    std::vector<ECBase::ECString> list130[6];
    std::vector<ECBase::ECString> v190;
    std::vector<ECBase::ECString> v1A0;
    std::vector<ECBase::ECString> v1B0;
    std::vector<ECBase::ECString> v1C0;
    std::vector<ECBase::ECString> v1D0;
    std::vector<ECBase::ECString> v1E0;
    std::vector<ECBase::ECString> v1F0;
    std::vector<ECBase::ECString> v200;
    std::vector<ECBase::ECString> v210;
    std::vector<ECBase::ECString> v220;
    std::vector<ECBase::ECString> v230;
};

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
    if (res.ptr != 0) {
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
        EnsureOne(list10[i]);
        EnsureOne(list70[i]);
        if (listD0[i].size() != list70[i].size())
            listD0[i].resize(list70[i].size(), 0);
    }
    EnsureOne(v190);
    EnsureOne(v1A0);
    EnsureOne(v1B0);
    EnsureOne(v1C0);
    EnsureOne(v1D0);
    EnsureOne(v1E0);
    EnsureOne(v1F0);
    EnsureOne(v200);
    EnsureOne(v220);
    EnsureOne(v210);
    EnsureOne(v230);
    return result;
}
