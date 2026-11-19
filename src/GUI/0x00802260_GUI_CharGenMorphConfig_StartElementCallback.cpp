namespace GUI {
class CharGenMorphConfig {
public:
    static void __cdecl StartElementCallback(void* userData, const char* name, const char** atts);
    void HandleElement(void* name, const char** atts, int count);
};

struct CharGenMorphUserData {
    void* parser;
    CharGenMorphConfig* config;
};
}

int __cdecl XML_GetSpecifiedAttributeCount(void* parser);

// FUNCTION: 0x00802260
void __cdecl GUI::CharGenMorphConfig::StartElementCallback(void* userData, const char* name, const char** atts)
{
    GUI::CharGenMorphUserData* ud = (GUI::CharGenMorphUserData*)userData;
    int count = XML_GetSpecifiedAttributeCount(ud->parser);
    ud->config->HandleElement((void*)name, atts, count);
}
