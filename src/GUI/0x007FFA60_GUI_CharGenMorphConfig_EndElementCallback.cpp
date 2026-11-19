// Candidate for 0x007FFA60 GUI::CharGenMorphConfig::EndElementCallback. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class CharGenMorphConfig {
public:
    static void __cdecl EndElementCallback(void* userData, void* name);
    void HandleEndElement(void* name);
};

struct CharGenMorphUserData {
    int unk0;
    CharGenMorphConfig* config;
};
}

// FUNCTION: 0x007FFA60
void __cdecl GUI::CharGenMorphConfig::EndElementCallback(void* userData, void* name)
{
    GUI::CharGenMorphUserData* ud = (GUI::CharGenMorphUserData*)userData;
    ud->config->HandleEndElement(name);
}
