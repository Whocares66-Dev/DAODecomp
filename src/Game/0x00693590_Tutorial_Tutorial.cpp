#include "Tutorial.h"

// Tutorial declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x00693590 Tutorial::~Tutorial
void EmitTutorialDestructor(Tutorial* object)
{
    object->Tutorial::~Tutorial();
}
