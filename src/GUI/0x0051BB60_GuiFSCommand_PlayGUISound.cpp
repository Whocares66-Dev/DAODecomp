#include "ECBase/ECString.h"

class String {
public:
    int WideToLongSigned();
};

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, void* column);
};
}

class GuiFSCommand {
public:
    static void PlayGUISound(int unused, const char* text);
};

// FUNCTION: 0x0051BB60
void GuiFSCommand::PlayGUISound(int unused, const char* text)
{
    ECBase::ECString full(text);
    unsigned pos = full.find(L' ', 0);
    ECBase::ECString name = full.CheckedSubstring(0, pos);
    int row = ((String*)&name)->WideToLongSigned();
    ECBase::ECString column = full.CheckedSubstring(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->PlayGUISound(row, &column);
}
