#include "PCH/GUIPCH.h"
#include "Messages/MessageFactoryRegistry.h"
#include "ECBase/ECString.h"
#include "PartyBackpackChangedMessage.h"
#include "PartyPlotItemsChangedMessage.h"
#include "ContainerChangedMessage.h"
#include "SelectedGUICharacterChangedMessage.h"
#include "SetItemListFilterMessage.h"
#include "ClearNewlyAcquiredFlagMessage.h"
#include "SetBackpackSortMessage.h"

// From src/Messaging/0x00732280_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732280 MessageFactoryRegistry::RegisterText<PartyBackpackChangedMessage>
template void MessageFactoryRegistry::RegisterText<PartyBackpackChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732340_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732340 MessageFactoryRegistry::RegisterText<PartyPlotItemsChangedMessage>
template void MessageFactoryRegistry::RegisterText<PartyPlotItemsChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732400_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732400 MessageFactoryRegistry::RegisterText<ContainerChangedMessage>
template void MessageFactoryRegistry::RegisterText<ContainerChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x007324C0_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x007324C0 MessageFactoryRegistry::RegisterText<SelectedGUICharacterChangedMessage>
template void MessageFactoryRegistry::RegisterText<SelectedGUICharacterChangedMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732580_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732580 MessageFactoryRegistry::RegisterText<SetItemListFilterMessage>
template void MessageFactoryRegistry::RegisterText<SetItemListFilterMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732640_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732640 MessageFactoryRegistry::RegisterText<ClearNewlyAcquiredFlagMessage>
template void MessageFactoryRegistry::RegisterText<ClearNewlyAcquiredFlagMessage>(const ECBase::ECString &name);

// From src/Messaging/0x00732700_MessageFactoryRegistry_RegisterText.cpp
// FUNCTION: 0x00732700 MessageFactoryRegistry::RegisterText<SetBackpackSortMessage>
template void MessageFactoryRegistry::RegisterText<SetBackpackSortMessage>(const ECBase::ECString &name);
