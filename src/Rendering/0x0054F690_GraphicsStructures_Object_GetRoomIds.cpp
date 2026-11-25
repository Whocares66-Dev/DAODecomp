#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0054F690
void GraphicsStructures::Object::GetRoomIds(int* roomId1, int* roomId2)
{
    *roomId1 = this->roomId1;
    *roomId2 = this->roomId2;
}
