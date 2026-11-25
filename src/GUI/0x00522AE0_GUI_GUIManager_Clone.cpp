#include "GUI/GUIManager.h"

// FUNCTION: 0x00522AE0
void* GUI::GUIManager::Clone()
{
    return new GUI::GUIManager(*this);
}
