// Candidate for 0x00522BF0 GUI::GUIManager::PlaySound.

#include "SoundManager.h"
#include "GUI/GUIManager.h"



// FUNCTION: 0x00522BF0
void GUI::GUIManager::PlaySound(void* eventName)
{
    SoundManager::Get()->PlayOneShot((ECBase::ECString *)(eventName), 0, 0, 0);
}
