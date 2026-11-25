#include "ChanterBoard.h"

// ChanterBoard declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x006F32D0 ChanterBoard::~ChanterBoard
void EmitChanterBoardDestructor(ChanterBoard* object)
{
    object->ChanterBoard::~ChanterBoard();
}
