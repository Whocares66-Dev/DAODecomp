#include "GUI/CharGenMorphConfig.h"
#include <string>
#include <vector>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace GUI {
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

// FUNCTION: 0x007FFC10
GUI::CharGenMorphConfig::~CharGenMorphConfig()
{
}

// FUNCTION: 0x00802CD0
GUI::CharGenMorphConfig::CharGenMorphConfig()
{
}
