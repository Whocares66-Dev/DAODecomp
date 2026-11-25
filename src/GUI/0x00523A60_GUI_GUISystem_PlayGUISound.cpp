// Candidate for 0x00523A60 GUI::GUISystem::PlayGUISound. Check: python tools/daocheck.py <this file>

#include "GUI/GUISystem.h"
namespace GUI {


}

// FUNCTION: 0x00523A60
void GUI::GUISystem::PlayGUISound(int row, void* column)
{
    GUI::GUIManager::Get()->PlayGUISound(row, *(const ECBase::ECString*)column);
}
