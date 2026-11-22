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
namespace SmartData {
class IAttribute;
class NamedMemberLookup;
template<class T> class IndexedPointerMemberLookup;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int hash, void* attr);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(std::wstring* name, unsigned int hash);
    int unk4[14];
};
}
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> NamedMembers;
typedef SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup<ItemRepository*>, SmartData::InternalStorage, SmartData::ObserverNotification> InventoryAttribute;

namespace SmartData {
class SmartObject : public Messages::MessageReceiver {
public:
    virtual void* Clone();
    int unk8[5];
    NamedMembers namedMembers;
};
}

class CResRef {
public:
    void SetFromWideCString(void* out, const wchar_t* name);  // 0x00A2A140
    unsigned char raw[0x41];
};

class ItemRepository {
public:
    ItemRepository(unsigned int owner);
    int unk0[0x50/4];  // 0x0080D310
};

class AIMaster {
public:
    int SetAILevel(CCObject* object, unsigned int level);  // 0x0064B400
};

class CClientExoApp {
public:
    int pad[0x1ac / 4];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;

unsigned int Crc32Wide(void* data, int length);  // 0x004CA9A0

class CCPlaceable : public CGameObject {
public:
    void InitFields();

    SmartData::SmartObject smartObject; // +0x18
    char pad070[0x1ea];
    unsigned char isPlotGiver;           // +0x25A
    char pad25B[0x1E9];                  // +0x25B
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> isPlaceable;                      // +0x444
    int placeableName[13];               // +0x454
    int primaryAction[13];               // +0x488
    int secondaryAction[13];             // +0x4BC
    unsigned short appearance;           // +0x4F0
    CResRef artMode;                     // +0x4F2
    CResRef field533;                    // +0x533
    char pad574[0x1c];                   // +0x574
    LocString locString590;              // +0x590
    LocString locPopupText;              // +0x5B8
    int pickLock;                        // +0x5E0
    int keyRequired;                     // +0x5E4
    int autoRemoveKey;                   // +0x5E8
    int trapDetected;                    // +0x5EC
    int unk5F0;                          // +0x5F0
    int unk5F4;                          // +0x5F4
    int trapDisarmable;                  // +0x5F8
    int groundPile;                      // +0x5FC
    int isBodyBag;                       // +0x600
    int unk604;                          // +0x604
    int unk608;                          // +0x608
    int unk60C;                          // +0x60C
    unsigned char usesOwnRoom;           // +0x610
    char pad611[3];                      // +0x611
    int dieWhenEmpty;                    // +0x614
    int cannotAddItems;                  // +0x618
    unsigned char unk61C;                // +0x61C
    char pad61D[3];                      // +0x61D
    int isStatic;                        // +0x620
    int noObjectId;                      // +0x624
    int trapFlag;                        // +0x628
    int trapDetectable;                  // +0x62C
    int trapOneShot;                     // +0x630
    int unk634;                          // +0x634
    unsigned char baseType;              // +0x638
    char pad639[3];                      // +0x639
    float turnRate;                      // +0x63C
    unsigned char unk640;                // +0x640
    char pad641[3];                      // +0x641
    int trapDetection;                   // +0x644
    int trapDisarm;                      // +0x648
    unsigned char trapType;              // +0x64C
    char pad64D[7];                      // +0x64D
    PlaceableStateTable* stateTable;     // +0x654
    unsigned short state;                // +0x658
    char pad65A[2];                      // +0x65A
    float roomDarkness;                  // +0x65C
    unsigned int trapCreator;            // +0x660
    unsigned int lootableObjectId;       // +0x664
    unsigned short bodyBagAppearanceType;// +0x668
    char pad66A[2];                      // +0x66A
    int health;                          // +0x66C
    int maxHealth;                       // +0x670
    float occlusionFactor;               // +0x674
    InventoryAttribute inventory;               // +0x678
    int unk688;
    unsigned short action;               // +0x68C
    char pad68E[2];                      // +0x68E
    int* walkPatches;                    // +0x690
    unsigned int walkPatchCount;         // +0x694
    char pad698[0x10];                   // +0x698
    int roomId1;                         // +0x6A8
    int roomId2;                         // +0x6AC
    int doorMoving;                      // +0x6B0
    char pad6B4[8];                      // +0x6B4
    int treasureRank;                    // +0x6BC
    int treasureCategory;                // +0x6C0
    unsigned int interactionMarker;      // +0x6C4
    float height;                        // +0x6C8
    unsigned char stateAnimationPlaying; // +0x6CC
    unsigned char collisionEventRaised;  // +0x6CD
    char pad6CE[2];                      // +0x6CE
    int spawnHandled;                    // +0x6D0
    unsigned char loadFinished;          // +0x6D4
    char pad6D5[3];                      // +0x6D5
    int collisionMask;                   // +0x6D8
    float targetFacing;                  // +0x6DC
    unsigned char turning;               // +0x6E0
    char pad6E1[3];                      // +0x6E1
    int roomSeenState;                   // +0x6E4
};

// FUNCTION: 0x0074EA90
void CCPlaceable::InitFields()
{
    smartObject.RegisterClass();
    NamedMembers* table;
    {
        std::wstring name(L"IsPlaceable");
        table = &smartObject.namedMembers;
        wchar_t* p = name.ptr;
        if (name.cap < 8)
            p = name.buf;
        unsigned int h = Crc32Wide(p, name.size);
        table->AddMember(h, &isPlaceable);
        table->SetMemberName(&name, h);
    }
    {
        std::wstring name(L"PlaceableName");
        wchar_t* p = name.ptr;
        if (name.cap < 8)
            p = name.buf;
        unsigned int h = Crc32Wide(p, name.size);
        table->AddMember(h, placeableName);
        table->SetMemberName(&name, h);
    }
    {
        std::wstring name(L"PrimaryAction");
        wchar_t* p = name.ptr;
        if (name.cap < 8)
            p = name.buf;
        unsigned int h = Crc32Wide(p, name.size);
        table->AddMember(h, primaryAction);
        table->SetMemberName(&name, h);
    }
    {
        std::wstring name(L"SecondaryAction");
        wchar_t* p = name.ptr;
        if (name.cap < 8)
            p = name.buf;
        unsigned int h = Crc32Wide(p, name.size);
        table->AddMember(h, secondaryAction);
        table->SetMemberName(&name, h);
    }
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
    {
        std::wstring name(L"Inventory");
        wchar_t* p = name.ptr;
        if (name.cap < 8)
            p = name.buf;
        unsigned int h = Crc32Wide(p, name.size);
        table->AddMember(h, &inventory);
        table->SetMemberName(&name, h);
    }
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
