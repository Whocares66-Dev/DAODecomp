#include "ECBase/ECString.h"

class String {
public:
    int WideToLongSigned();
};

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void StopGUISound(int row, ECBase::ECString* column);
};
}

class GuiFSCommand {
public:
    static void StopGUISound(int unused, const char* text);
};

// FUNCTION: 0x0051BC50
void GuiFSCommand::StopGUISound(int unused, const char* text)
{
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    ECBase::ECString first = str.CheckedSubstring(0, pos);
    int row = ((String*)&first)->WideToLongSigned();
    ECBase::ECString column = str.CheckedSubstring(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->StopGUISound(row, &column);
}
