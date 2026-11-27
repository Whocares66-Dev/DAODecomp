#include "GUI/GUIPaperdoll.h"

// FUNCTION: 0x007B1650 GUI::GUIPaperdoll::Command::~Command
void ForceCommandDestructor(GUI::GUIPaperdoll::Command* c)
{
    c->GUI::GUIPaperdoll::Command::~Command();
}
