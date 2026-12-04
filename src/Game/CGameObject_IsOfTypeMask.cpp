// The original translation unit of the object 0x00A581F0..0x00A58210 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "CGameObject.h"
#include "ECBase/ECString.h"
#include "Gff4/Template.h"
#include "RimLoadedMessage.h"
#include "Messages/DataStream.h"
#include <new>

// From src/Game/0x00A581F0_CGameObject_IsOfTypeMask.cpp
// FUNCTION: 0x00A581F0
bool CGameObject::IsOfTypeMask(unsigned int mask)
{
    return ((1u << (typeId - 1)) & mask) != 0;
}
