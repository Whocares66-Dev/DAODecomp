#include "ChanterBoard.h"
#include "ChanterEntry.h"
#include "LocString.h"

template<> ECBase::ECDynArray<ChanterEntry*>::ECDynArray(unsigned int);
template<> void std::vector<ChanterEntry*>::_Tidy() throw();

// FUNCTION: 0x006F3070
ChanterBoard::ChanterBoard()
    : field58(ECBase::ECDynArray<ChanterEntry*>(0)), field74(LocString()), fieldA8(ECBase::ECString())
{
    AddNamedMember(L"ChanterEntries", &field58);
    AddNamedMember(L"Header", &field74);
    AddNamedMember(L"Texture", &fieldA8);
}

// FUNCTION: 0x006F32D0 ChanterBoard::~ChanterBoard
void EmitChanterBoardDestructor(ChanterBoard* object)
{
    object->ChanterBoard::~ChanterBoard();
}
