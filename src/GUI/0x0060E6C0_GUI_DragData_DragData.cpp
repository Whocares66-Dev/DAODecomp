#include "GUI/DragData.h"

// DragData declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x0060E6C0 GUI::DragData::~DragData
void EmitDragDataDestructor(GUI::DragData* object)
{
    object->GUI::DragData::~DragData();
}
