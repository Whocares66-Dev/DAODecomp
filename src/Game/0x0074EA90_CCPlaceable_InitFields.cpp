#include "CResRef.h"
#include "ItemRepository.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CCPlaceable.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <new>
#include <CGameObject.h>
#include <Messages/MessageReceiver.h>
#include <StdWString.h>
#include <LocString.h>

class AIMaster;
class CCObject;
class CResRef;
class ItemRepository;
class PlaceableStateTable;

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> NamedMembers;
typedef SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup<ItemRepository*>, SmartData::InternalStorage, SmartData::ObserverNotification> InventoryAttribute;






extern CClientExoApp* g_clientExoApp;

unsigned int Crc32Wide(void* data, int length);  // 0x004CA9A0


// The original hashes each member name through a reference to the caller's temporary: an inline helper called with a
// literal. A named ECString local hashed with an inline c_str() would get a /GS buffer cookie the original lacks.
__forceinline void RegisterNamedMember(NamedMembers* table, const ECBase::ECString& name, void* attr)
{
    unsigned int h = Crc32Wide((void*)name.c_str(), name.size());
    table->AddMember(h, attr);
    table->SetMemberName((ECBase::ECString*)&name, h);
}

// FUNCTION: 0x0074EA90
void CCPlaceable::InitFields()
{
    smartObject.RegisterClass();
    RegisterNamedMember(&smartObject.namedMembers, L"IsPlaceable", &isPlaceable);
    RegisterNamedMember(&smartObject.namedMembers, L"PlaceableName", placeableName);
    RegisterNamedMember(&smartObject.namedMembers, L"PrimaryAction", primaryAction);
    RegisterNamedMember(&smartObject.namedMembers, L"SecondaryAction", secondaryAction);
    turnRate = 0.0f;
    autoRemoveKey = 1;
    trapDisarmable = 1;
    unk61C = 1;
    cannotAddItems = 1;
    usesOwnRoom = 1;
    spawnHandled = 0;
    unk60C = 0;
    trapDetected = 0;
    unk5F4 = 0;
    pickLock = 10;
    keyRequired = 0;
    unk604 = 0;
    unk5F0 = 0;
    groundPile = 0;
    isPlotGiver = 0;
    isBodyBag = 0;
    unk608 = 0;
    dieWhenEmpty = 0;
    collisionEventRaised = 0;
    loadFinished = 0;
    isStatic = 0;
    appearance = 0;
    unk640 = 5;
    state = 0;
    baseType = 0;
    {
        struct { int words[17]; } scratch;
        artMode.SetFromWideCString(&scratch, L"");
    }
    LocString().CopyTo(&locString590);
    LocString().CopyTo(&locPopupText);
    roomDarkness = 0.0f;
    stateTable = 0;
    RegisterNamedMember(&smartObject.namedMembers, L"Inventory", &inventory);
    trapCreator = 0xffffffff;
    trapDetection = 0;
    trapFlag = 0;
    trapDisarm = 0;
    trapDisarmable = 1;
    trapDetectable = 1;
    trapOneShot = 1;
    unk634 = 0;
    trapType = 0xff;
    health = 0;
    maxHealth = 0;
    lootableObjectId = 0xffffffff;
    bodyBagAppearanceType = 0;
    stateTable = 0;
    state = 0;
    unk688 = 0;
    stateAnimationPlaying = 0;
    action = 0;
    roomId1 = -1;
    roomId2 = -1;
    doorMoving = 0;
    if (CGameObject_data.Get() == -1) noObjectId = 1; else noObjectId = 0;
    ItemRepository* repo = new ItemRepository(CGameObject_data.Get());
    inventory.vf54((unsigned int)repo);
    g_clientExoApp->aiMaster->SetAILevel((CCObject*)this, 0);
    height = 0.0f;
    targetFacing = 0.0f;
    treasureRank = 0;
    treasureCategory = 0;
    interactionMarker = 0;
    collisionMask = -1;
    turning = 0;
    roomSeenState = 1;
    vf68();
}
