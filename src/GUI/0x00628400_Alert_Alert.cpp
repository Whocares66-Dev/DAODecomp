#include "Alert.h"

// Alert declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x00628400 Alert::~Alert
void EmitAlertDestructor(Alert* object)
{
    object->Alert::~Alert();
}
