#include "GUI/CharGenMorphConfig.h"
#include "Resources.h"
#include "XMLParser2/ExpatApi.h"
#include "XMLParser2/IXMLParser.h"

// ECDynArray<ECString>'s destructor tail-calls the out-of-line vector
// destructor at 0x00406A60.
template <> std::vector<ECBase::ECString>::~vector();

namespace XMLParser2
{
IXMLParser *__cdecl CreateXMLParser(void *buffer, unsigned int length);
void __cdecl DestroyXMLParser(IXMLParser *parser);
} // namespace XMLParser2

extern "C" int __cdecl XML_GetSpecifiedAttributeCount(void *parser);
extern const unsigned int DAT_00AF046C;

namespace
{
struct CharGenMorphUserData
{
    void *parser;
    GUI::CharGenMorphConfig *config;
};

__forceinline void EnsureOne(std::vector<ECBase::ECString> &entries)
{
    if (entries.empty())
    {
        entries.push_back(L"");
    }
}
} // namespace

// FUNCTION: 0x007FF990
void GUI::CharGenMorphConfig::HandleEndElement(const wchar_t *)
{
    const unsigned int count = ptrs0.size();
    if (count > 0)
    {
        ptrs0.pop_back();
    }
}

// FUNCTION: 0x007FFA60
void __cdecl GUI::CharGenMorphConfig::EndElementCallback(void *userData, const wchar_t *name)
{
    CharGenMorphUserData *data = static_cast<CharGenMorphUserData *>(userData);
    data->config->HandleEndElement(name);
}

// FUNCTION: 0x007FFC10
GUI::CharGenMorphConfig::~CharGenMorphConfig()
{
}

// FUNCTION: 0x00802260
void __cdecl GUI::CharGenMorphConfig::StartElementCallback(void *userData, const wchar_t *name, const wchar_t **atts)
{
    CharGenMorphUserData *data = static_cast<CharGenMorphUserData *>(userData);
    int count = XML_GetSpecifiedAttributeCount(data->parser);
    data->config->HandleElement(name, atts, count);
}

// FUNCTION: 0x00802290
bool GUI::CharGenMorphConfig::Load(const ECBase::ECString &resourceName)
{
    bool result = false;
    Resources res = Resources::Find(resourceName, DAT_00AF046C);
    if (res.resource != 0)
    {
        XMLParser2::IXMLParser *parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        void *expat = reinterpret_cast<void *>(parser->GetExpatParser());
        CharGenMorphUserData data;
        data.parser = expat;
        data.config = this;
        XML_SetUserData(expat, &data);
        XML_SetElementHandler(expat, reinterpret_cast<void *>(StartElementCallback),
                              reinterpret_cast<void *>(EndElementCallback));
        parser->Parse();
        XMLParser2::DestroyXMLParser(parser);
        result = ptrs0.size() == 0;
    }
    for (int i = 0; i < 6; ++i)
    {
        EnsureOne(headPresets[i]);
        EnsureOne(list70[i]);
        if (listD0[i].size() != list70[i].size())
        {
            listD0[i].resize(list70[i].size(), 0);
        }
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

// FUNCTION: 0x00802CD0
GUI::CharGenMorphConfig::CharGenMorphConfig()
{
}

// FUNCTION: 0x008042D0
GUI::CharGenMorphConfig *__cdecl GUI::CharGenMorphConfig::Get()
{
    static bool s_loaded = false;
    static GUI::CharGenMorphConfig s_instance;
    if (!s_loaded)
    {
        s_instance.Load(L"CharGenMorphCfg.xml");
        s_loaded = true;
    }
    return &s_instance;
}
