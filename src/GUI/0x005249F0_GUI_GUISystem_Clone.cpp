// Candidate for 0x005249F0 GUI::GUISystem::Clone.

#include "GUI/GUISystem.h"
namespace GUI {


}

// FUNCTION: 0x005249F0
void* GUI::GUISystem::Clone()
{
    return new GUISystem(*this);
}
