// The original translation unit of the object 0x005D1FA0..0x005D1FF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CRoom.h"

// FUNCTION: 0x005D1FA0
void CRoom::SetModelHandle(unsigned int index, Graphics::IBaseObject *value)
{
    modelHandles[index] = value;
}
