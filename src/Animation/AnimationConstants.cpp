#include "PCH/GamePCH.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"

// Built at startup (0x00AD4770, 0x00AD4790; true GOG TU sits between CRules 0x00AD4760 and CNetLayer 0x00AD47B0).
static ECBase::ECString s_paperdollTag(L"paperdoll");
static ECBase::ECString s_playerTag(L"player");

// FUNCTION: 0x00AD4770 `dynamic initializer for 's_paperdollTag''
// FUNCTION: 0x00AD4790 `dynamic initializer for 's_playerTag''
// FUNCTION: 0x00AD9310 `dynamic atexit destructor for 's_paperdollTag''
// FUNCTION: 0x00AD9320 `dynamic atexit destructor for 's_playerTag''
