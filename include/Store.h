#pragma once
#include "NoWinClassMacros.h"
// Store: a merchant (CCObject + ItemPossessor, 0x4A0 bytes).
// sizeof 0x4A0 (structs.csv / matched files).
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "Messages/ClassInfo.h"
#include "CCObject.h"
#include "ItemLocation.h"
#include "ItemPossessor.h"
#include "NoWinClassMacros.h"
#include <string>
#include <vector>
#include <stddef.h>
#include "ItemRepository.h"
class BuyItemMessage;
class CResGFF;
class ItemRepository;
class SellItemMessage;
namespace Gff4
{
class BlockRef;
}
class CloseStoreMessage;
class OpenStoreMessage;

class Store : public CCObject, public ItemPossessor
{
  public:
    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE() // StaticClassInfo 0x007EB340
    virtual int vf1C0(int, int);         // new slot 112, 0x00A21F90
    virtual void vf1C4();                // new slot 113, 0x005BDCF0
    virtual int LoadTemplate(void *resref, bool skipItems,
                             int unused);       // new slot 114, 0x007EB3A0
    virtual ~Store();                           // override slot 0, 0x007EBDB0
    virtual void *GetItemContainer();           // override slot 13, 0x00750EC0
    virtual Store *AsStore();                   // override slot 20, 0x0079AF30 (returns this)
    virtual void SaveToStruct(void *saveBlock); // override slot 21, 0x007EB510
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // override slot 23, 0x007EBDD0
    virtual int LoadFromStruct(void *saveStruct); // override slot 34, 0x007EC0B0
    virtual void RestoreState();                  // override slot 86, 0x005BDCF0
    virtual void Update();                        // override slot 87, 0x005BDCF0
    virtual Messages::ClassInfo *GetClassInfo();  // override slot 0 of the table at +24, 0x007EBCE0
    virtual Store *Clone();                       // covariant: the body 0x007ED2D0 (slot 5 of the table
                                                  // at +24); 0x007ED7D0 is the return adjuster (slot 1)
    virtual void RegisterClass();                 // override slot 2 of the table at +24, 0x007ED810
    virtual void RegisterMessageHandlers();       // override slot 3 of the table at +24, 0x007ED7E0
    // virtual ~Store();  // override slot 4 of the table at +24, 0x007EBCA0 (not
    // declared: secondary table) virtual ~Store();  // override slot 2 of the
    // table at +32, 0x007EBCC0 (not declared: secondary table) virtual ~Store();
    // // override slot 1 of the table at +52, 0x007EBC90 (not declared: secondary
    // table) virtual ~Store();  // override slot 0 of the table at +56,
    // 0x007EBCB0 (not declared: secondary table) virtual ~Store();  // override
    // slot 0 of the table at +112, 0x007EBC80 (not declared: secondary table)
    // virtual ~Store();  // override slot 0 of the table at +1088, 0x007EBCD0
    // (not declared: secondary table) ItemPossessor overrides (table at +0x440)
    virtual void *FindItemByTag(void *tag);                      // override slot 1 of the table at +1088, 0x007EB4E0
    virtual unsigned int GetOwnerId();                           // override slot 5 of the table at +1088, 0x007EBCF0
    virtual ItemLocation *GetItemLocation();                     // override slot 6 of the table at +1088, 0x007EB500
    bool BuyItem(CCCreature *creature, CCItem *item, int count); // 0x007ECF00
    int GetBuyPrice(CCItem *item, int count);                    // 0x007EB770
    int GetSellPrice(CCItem *item, int count);                   // 0x007EB6F0
    bool HandleMessage_BuyItemMessage(const ::BuyItemMessage &message);       // 0x007ED340
    bool HandleMessage_OpenStoreMessage(const ::OpenStoreMessage &message);   // 0x007EB9D0
    bool HandleMessage_SellItemMessage(const ::SellItemMessage &message);     // 0x007EC740
    bool HandleMessage_CloseStoreMessage(const ::CloseStoreMessage &message); // 0x007EC8B0
    unsigned int LoadFromAreaStruct(CResGFF *gff, unsigned int *structHandle,
                                    Gff4::BlockRef *blockRef);    // 0x007EB7F0
    void RegisterHandler_BuyItemMessage();                        // 0x007ED770
    void RegisterHandler_CloseStoreMessage();                     // 0x007ED270
    void RegisterHandler_OpenStoreMessage();                      // 0x007EBAE0
    void RegisterHandler_SellItemMessage();                       // 0x007ED210
    bool SellItem(CCCreature *creature, CCItem *item, int count); // 0x007EC2C0
    Store(const Store &source);                                   // 0x007EC4F0
    Store();                                                      // 0x007ED830
    int WillBuy(CCItem *item, int unused, int count);             // 0x007EBD00

    SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup> inventory; // +0x444
    SmartData::Attribute<int> markUp;                                                        // +0x454
    SmartData::Attribute<int> markDown;                                                      // +0x464
    int money;                                                                               // +0x474
    int maxBuyPrice;                                                                         // +0x478
    ECBase::ECDynArray<unsigned int> willNotBuy;                                             // +0x47C
    ECBase::ECDynArray<unsigned int> willOnlyBuy;                                            // +0x48C
    char pad_049C[0x4]; // +0x49C to the end, nothing proves a field

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
  public:
    bool HandleMessage(const ::BuyItemMessage &message);
    bool HandleMessage(const ::CloseStoreMessage &message);
    bool HandleMessage(const ::OpenStoreMessage &message);
    bool HandleMessage(const ::SellItemMessage &message);
};
typedef char Store_off_inventory[offsetof(Store, inventory) == 0x444 ? 1 : -1];
typedef char Store_off_markUp[offsetof(Store, markUp) == 0x454 ? 1 : -1];
typedef char Store_off_markDown[offsetof(Store, markDown) == 0x464 ? 1 : -1];
typedef char Store_off_money[offsetof(Store, money) == 0x474 ? 1 : -1];
typedef char Store_off_maxBuyPrice[offsetof(Store, maxBuyPrice) == 0x478 ? 1 : -1];
typedef char Store_off_willNotBuy[offsetof(Store, willNotBuy) == 0x47C ? 1 : -1];
typedef char Store_off_willOnlyBuy[offsetof(Store, willOnlyBuy) == 0x48C ? 1 : -1];
typedef char Store_size[sizeof(Store) == 0x4A0 ? 1 : -1];
