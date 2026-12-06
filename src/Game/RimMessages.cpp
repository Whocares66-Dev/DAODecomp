// RIMTree::GetAddress_0x48 (0x00A58300), RimLoadedMessage::RimLoadedMessage (0x00A58330),
// and RimUnloadedMessage::RimUnloadedMessage (0x00A58390), split from src/Game/CGameObject.cpp
// (GOG boundary: immediately after CGameObject.obj at 0x00A582E0, immediately before
// RIMTreeManager::SendRimLoaded at 0x00A583F0 in src/Resources/RIMTree.cpp).

#include "PCH/CorePCH.h"
#include "ECBase/ECString.h"
#include "RimLoadedMessage.h"
#include "RimUnloadedMessage.h"
#include "RIMTreeManager.h"

// FUNCTION: 0x00A58300
ECBase::ECDynArray<ECBase::ECString> *RIMTree::GetAddress_0x48()
{
    return &rimNames;
}

// FUNCTION: 0x00A58330
RimLoadedMessage::RimLoadedMessage(const ECBase::ECString &name) : Messages::GameMessage(), rimName(name)
{
}

// FUNCTION: 0x00A58390
RimUnloadedMessage::RimUnloadedMessage(const ECBase::ECString &n) : name(n)
{
}
