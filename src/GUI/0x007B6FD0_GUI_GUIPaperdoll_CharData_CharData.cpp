#include "GUI/GUIPaperdollEntries.h"

// CharData declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x007B6FD0 GUI::GUIPaperdoll::CharData::~CharData
void EmitGUIPaperdollCharDataDestructor(GUI::GUIPaperdoll::CharData* object)
{
    object->GUI::GUIPaperdoll::CharData::~CharData();
}
