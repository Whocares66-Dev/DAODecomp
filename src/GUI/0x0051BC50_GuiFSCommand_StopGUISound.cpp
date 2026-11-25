#include "GUI/GUIManager.h"
#include "GuiFSCommand.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x0051BC50
void GuiFSCommand::StopGUISound(int unused, const char* text)
{
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    ECBase::ECString first = str.CheckedSubstring(0, pos);
    int row = first.WideToLongSigned();
    ECBase::ECString column = str.CheckedSubstring(pos + 1, 0xffffffff);
    GUI::GUIManager::Get()->StopGUISound(row, column);
}