#include "ECBase/ECString.h"

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlaySound(const ECBase::ECString& eventName);
};
}

class GuiFSCommand {
public:
    static void PlaySound(int unused, const char* name);
};

// FUNCTION: 0x0051D300
void GuiFSCommand::PlaySound(int unused, const char* name)
{
    ECBase::ECString local(name);
    GUI::GUIManager::Get()->PlaySound(local.c_str());
}
