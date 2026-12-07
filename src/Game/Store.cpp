// The original translation unit of the object 0x007EB340..0x007EDB60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Store: a merchant (CCObject + ItemPossessor), 0x007EB340..0x007ED830.
#include "PCH/GamePCH.h"
#include "Store.h"
#include "MapWithDescriptor.h"
#include "CResGFF.h"
#include "Messages/MessageFactoryRegistry.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_WriteBarrier)
#include <new>
#include "CCParty.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#ifdef GetClassInfo
#undef GetClassInfo
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif
#include "CCObject.h"
#include "CCItem.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CExoGFF.h"
#include "CResRef.h"
#include "ResRef.h"
#include "Inventory.h"
#include "ItemLocation.h"
#include "ItemPossessor.h"
#include "ItemRepository.h"
#include "ItemMove.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
#include "Money.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/BlockRef.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "SmartData/IAttribute.h"
#include "BuyItemMessage.h"
#include "SellItemMessage.h"
#include "OpenStoreMessage.h"
#include "CloseStoreMessage.h"
#include "SetFullScreenGUIMessage.h"
#include "GUI/InvokeCallbackMessage.h"
#include "Gff4/FieldIds.h"
#include "Messages/DataStream.h"

Messages::ClassInfo BuyItemMessage::s_classInfo = {-1, 0};
Messages::ClassInfo SellItemMessage::s_classInfo = {-1, 0};
Messages::ClassInfo Store::s_classInfo = {-1, 0};

unsigned int BuyItemMessage::GetType::s_guard;
unsigned int SellItemMessage::GetType::s_guard;

extern unsigned int g_inventoryFlags;

// Out-of-line VC8 template code the exe calls.
template __declspec(noinline) bool std::vector<unsigned int>::empty() const;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

namespace
{
// The template's name, converted at a stack address for the copy assignment.
struct TemplateName
{
    explicit TemplateName(const char *text) : value(text)
    {
    }
    ECBase::ECString value;
};

struct InventoryFlagGuard
{
    unsigned int saved;
    __forceinline explicit InventoryFlagGuard(unsigned int flags) : saved(g_inventoryFlags)
    {
        g_inventoryFlags |= flags;
    }
    __forceinline ~InventoryFlagGuard()
    {
        g_inventoryFlags = saved;
    }
};

// The public handle exposes only the destructor slot; traversal goes through
// the implementation interface.
__forceinline bool IteratorValid(const ItemIteratorHandle &it)
{
    ItemIteratorImpl *handle = reinterpret_cast<ItemIteratorImpl *>(it.handle);
    return handle && handle->IsValidBool();
}

__forceinline CCItem *IteratorCurrent(const ItemIteratorHandle &it)
{
    ItemIteratorImpl *handle = reinterpret_cast<ItemIteratorImpl *>(it.handle);
    return handle ? handle->Current() : 0;
}

__forceinline void IteratorNext(const ItemIteratorHandle &it)
{
    ItemIteratorImpl *handle = reinterpret_cast<ItemIteratorImpl *>(it.handle);
    if (handle)
        handle->Next();
}

__forceinline void AppendList(ECBase::ECDynArray<unsigned int> &vec, unsigned int val, unsigned int &value,
                              unsigned int *&where)
{
    unsigned int *first = vec.RawFirst();
    value = val;
    unsigned int sz = first == 0 ? 0 : static_cast<unsigned int>(vec.RawLast() - first);
    _WriteBarrier();
    unsigned int cap = first == 0 ? 0 : static_cast<unsigned int>(vec.capacity());
    if (sz < cap)
    {
        unsigned int *q = vec.RawLast();
        *q = static_cast<volatile unsigned int &>(value);
        vec.RawLastRef() = q + 1;
    }
    else
    {
        unsigned int *last = vec.RawLast();
        static_cast<unsigned int *volatile &>(where) = last;
        if (first > last)
        {
            _invalid_parameter_noinfo();
            last = static_cast<unsigned int *volatile &>(where);
        }
        std::vector<unsigned int>::iterator it;
        it._Mycont = &vec;
        it._Myptr = last;
        vec.insert(it, value);
    }
}

__forceinline unsigned int ReadDword(Gff4::BlockRef *block, unsigned int id, unsigned int value)
{
    return block->GetRawDword(id, &value);
}

__forceinline void Append(ECBase::ECDynArray<unsigned int> &vec, const unsigned int &value)
{
    unsigned int size = vec.RawFirst() == 0 ? 0 : vec.RawLast() - vec.RawFirst();
    unsigned int cap = vec.RawFirst() == 0 ? 0 : vec.capacity();
    if (size < cap)
    {
        unsigned int *last = vec.RawLast();
        *last = value;
        vec.RawLastRef() = last + 1;
    }
    else
    {
        unsigned int *where = vec.RawLast();
        if (vec.RawFirst() > where)
            _invalid_parameter_noinfo();
        std::vector<unsigned int>::iterator it;
        it._Mycont = &vec;
        it._Myptr = where;
        vec.insert(it, value);
    }
}

} // namespace

typedef Messages::Private::MemberFunctionMessageHandler<Store, BuyItemMessage, &Store::HandleMessage> BuyItemHandler;

typedef Messages::Private::MemberFunctionMessageHandler<Store, SellItemMessage, &Store::HandleMessage> SellItemHandler;

typedef Messages::Private::MemberFunctionMessageHandler<Store, OpenStoreMessage, &Store::HandleMessage>
    OpenStoreHandler;

typedef Messages::Private::MemberFunctionMessageHandler<Store, CloseStoreMessage, &Store::HandleMessage>
    CloseStoreHandler;

template <> inline BuyItemHandler::MemberFunctionMessageHandler();

template <> inline SellItemHandler::MemberFunctionMessageHandler();

template <> inline OpenStoreHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Store::HandleMessage_OpenStoreMessage);
}

template <> inline CloseStoreHandler::MemberFunctionMessageHandler();

template __declspec(noinline) std::vector<CCItem *>::iterator std::vector<CCItem *>::insert(iterator, CCItem *const &);

__forceinline void AppendItem(ECBase::ECDynArray<CCItem *> &vec, CCItem *const &value)
{
    unsigned int size = vec.RawFirst() == 0 ? 0 : vec.RawLast() - vec.RawFirst();
    unsigned int cap = vec.RawFirst() == 0 ? 0 : vec.capacity();
    if (size < cap)
    {
        CCItem **last = vec.RawLast();
        *last = value;
        vec.RawLastRef() = last + 1;
    }
    else
    {
        CCItem **where = vec.RawLast();
        if (vec.RawFirst() > where)
            _invalid_parameter_noinfo();
        std::vector<CCItem *>::iterator it;
        it._Mycont = &vec;
        it._Myptr = where;
        vec.insert(it, value);
    }
}

#include "SaveSchema.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "ListItemLocation.h"

static __forceinline void AddField(Gff4::Template *builder, unsigned int id, unsigned int value)
{
    builder->AddField(id, Gff4::FieldType(value));
}

#undef RegisterClass

// Keep the original register result for these side-effect-only overrides.

// From src/Messaging/0x007EAF60_BuyItemMessage_Create.cpp
// FUNCTION: 0x007EAF60
void *BuyItemMessage::Create()
{
    return new BuyItemMessage();
}

// From src/Messaging/0x007EAFE0_SellItemMessage_Create.cpp
// FUNCTION: 0x007EAFE0
void *SellItemMessage::Create()
{
    return new SellItemMessage();
}

// From src/Messaging/0x007EB060_CloseStoreMessage_Create.cpp
// FUNCTION: 0x007EB060
void *CloseStoreMessage::Create()
{
    return new CloseStoreMessage();
}

// From src/Messaging/0x007EB0C0_BuyItemMessage_GetType.cpp
// FUNCTION: 0x007EB0C0
void *BuyItemMessage::GetType()
{
    if ((BuyItemMessage::GetType::s_guard & 1) == 0)
    {
        BuyItemMessage::GetType::s_guard = BuyItemMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007EB0F0_BuyItemMessage_Clone.cpp
// FUNCTION: 0x007EB0F0
void *BuyItemMessage::Clone()
{
    return new BuyItemMessage(*this);
}

// From src/Messaging/0x007EB170_BuyItemMessage_InitType.cpp
// FUNCTION: 0x007EB170
void BuyItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007EB190_BuyItemMessage_GetName.cpp
// FUNCTION: 0x007EB190
void *BuyItemMessage::GetName()
{
    static ECBase::ECString s_name(L"BuyItemMessage");
    return &s_name;
}

// From src/Messaging/0x007EB200_SellItemMessage_GetType.cpp
// FUNCTION: 0x007EB200
void *SellItemMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007EB230_SellItemMessage_Clone.cpp
// FUNCTION: 0x007EB230
void *SellItemMessage::Clone()
{
    return new SellItemMessage(*this);
}

// From src/Messaging/0x007EB2B0_SellItemMessage_InitType.cpp
// FUNCTION: 0x007EB2B0
void SellItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007EB2D0_SellItemMessage_GetName.cpp
// FUNCTION: 0x007EB2D0
void *SellItemMessage::GetName()
{
    static ECBase::ECString s_name(L"SellItemMessage");
    return &s_name;
}

// the exe folds this body with 0x00773BD0
void SellItemMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt32(&creatureId);
    input->ReadUInt32(&itemId);
    input->ReadInt32(&count);
}

// FUNCTION: 0x007EB340
inline DAO_IMPLEMENT_CLASS_INFO(Store, SmartData::SmartObject::StaticClassInfo());

// FUNCTION: 0x007EB3A0
int Store::LoadTemplate(void *resref, bool skipItems, int unused)
{
    CExoGFF *gff = new CExoGFF(resref, 0x803);
    if (gff->loaded == 0)
    {
        delete gff;
        {
            ECBase::ECString s;
            ((ResRef *)resref)->ToString(&s);
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    const char *text = ((ResRef *)resref)->ToCString();
    wsA = TemplateName(text).value;
    this->ReadFields(gff, &root, skipItems ? 9u : 1u);
    delete gff;
    return 1;
}

// FUNCTION: 0x007EB4E0
void *Store::FindItemByTag(void *tag)
{
    return inventory.Get()->FindByTag(*(const ECBase::ECString *)tag);
}

// FUNCTION: 0x007EB500
ItemLocation *Store::GetItemLocation()
{
    return inventory.Get();
}

// FUNCTION: 0x007EB510
void Store::SaveToStruct(void *saveBlock)
{
    Gff4::BlockRef *block = (Gff4::BlockRef *)saveBlock;
    if (block->block != 0)
    {
        CCObject::SaveToStruct(block);
        int value = markDown.Get();
        block->SetInt32(Gff4::FieldId::SavegameStoreMarkDown, &value);
        value = markUp.Get();
        block->SetInt32(Gff4::FieldId::SavegameStoreMarkUp, &value);
        value = money;
        block->SetInt32(Gff4::FieldId::SavegameStoreGold, &value);
        value = maxBuyPrice;
        block->SetInt32(Gff4::FieldId::SavegameStoreMaxBuyPrice, &value);

        Gff4::BlockRef notBuy;
        block->GetStructFieldRef(&notBuy, Gff4::FieldId::SavegameStoreWillNotBuy);
        if (notBuy.block != 0)
        {
            notBuy.ResizeList(willNotBuy.size());
            for (unsigned int i = 0; i < willNotBuy.size(); ++i)
                notBuy.SetListElementDword(i, (int *)&willNotBuy[i]);
        }

        Gff4::BlockRef onlyBuy;
        block->GetStructFieldRef(&onlyBuy, Gff4::FieldId::SavegameStoreWillOnlyBuy);
        if (onlyBuy.block != 0)
        {
            onlyBuy.ResizeList(willOnlyBuy.size());
            for (unsigned int i = 0; i < willOnlyBuy.size(); ++i)
                onlyBuy.SetListElementDword(i, (int *)&willOnlyBuy[i]);
        }

        inventory.Get()->SaveItemList(block, Gff4::FieldId::SavegameStoreItemList);
    }
}

// FUNCTION: 0x007EB6F0
int Store::GetSellPrice(CCItem *item, int count)
{
    int cost = item->cost.Get();
    int sell;
    if (item->storeFlag.Get() == 1)
        sell = (int)(markUp.Get() / 100.0 * cost);
    else
        sell = (int)(markDown.Get() / 100.0 * cost);
    return (count > 0 ? count : 1) * sell;
}

// FUNCTION: 0x007EB770
int Store::GetBuyPrice(CCItem *item, int count)
{
    int cost = item->cost.Get();
    int sell;
    if (item->storeFlag.Get() == 2)
        sell = (int)(markDown.Get() / 100.0 * cost);
    else
        sell = (int)(markUp.Get() / 100.0 * cost);
    return (count > 0 ? count : 1) * sell;
}

// FUNCTION: 0x007EB7F0
unsigned int Store::LoadFromAreaStruct(CResGFF *gff, unsigned int *structHandle, Gff4::BlockRef *blockRef)
{
    int result = 0;

    vf68();
    if (blockRef->block != 0)
    {
        InventoryFlagGuard guard(2);
        void *defaultValue = 0;
        CResRef templateRef(blockRef->GetStringById(Gff4::FieldId::TemplateResRef,
                                                    *reinterpret_cast<const ECBase::ECString *>(&defaultValue)));
        result = LoadTemplate(&templateRef, true, 0);
        if (result != 0)
            result = LoadFromStruct(blockRef);
    }
    else
    {
        CResRef defaultRef;
        defaultRef.FromCString("");
        ResRef templateRef = gff->ReadFieldCResRef(structHandle, "TemplateResRef", &result, defaultRef);
        if (result != 0)
        {
            result = LoadTemplate(&templateRef, false, 0);
            if (result != 0)
                result = ReadFields(gff, structHandle, 2);
        }
    }

    int id = CGameObject_data.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&tagText, id);
    vf70(tagText.c_str());
    vf64();
    return result;
}

// FUNCTION: 0x007EB9D0
bool Store::HandleMessage_OpenStoreMessage(const ::OpenStoreMessage &message)
{
    SmartData::TokenManager::Get()->RegisterToken(L"Store", this);
    Messages::Send(&SetFullScreenGUIMessage(L"Store"),
                   reinterpret_cast<Messages::MessageReceiver *>(g_clientExoApp->GetGUISystem()));
    return true;
}

// FUNCTION: 0x007EBAE0
void Store::RegisterHandler_OpenStoreMessage()
{
    OpenStoreHandler *h = (OpenStoreHandler *)::operator new(0x10);
    if (h != 0)
    {
        h->OpenStoreHandler::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((OpenStoreMessage::GetType::s_guard & 1) == 0)
    {
        OpenStoreMessage::GetType::s_guard |= 1;
        OpenStoreMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &OpenStoreMessage::s_classInfo, h);
}

// FUNCTION: 0x007EBB40
Store::~Store()
{
    if (GetArea() != 0)
        RemoveFromArea();
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        int v = CGameObject_data.Get();
        module->RemoveNamedSlot(&tagText, v);
    }
    ItemRepository *repo = inventory.Get();
    if (repo != 0)
        delete repo;
    inventory.Set(0);
}

// FUNCTION: 0x007EBCE0
inline Messages::ClassInfo *Store::GetClassInfo()
{
    return StaticClassInfo();
}

// ItemPossessor's slot 5 (this is the ItemPossessor at +0x440); CCCreature's
// and CCPlaceable's are the same body.
// FUNCTION: 0x007EBCF0
inline unsigned int Store::GetOwnerId()
{
    return CGameObject_data.Get();
}

// FUNCTION: 0x007EBD00
int Store::WillBuy(CCItem *item, int unused, int count)
{
    bool listed = true;
    if (!willNotBuy.empty())
    {
        unsigned int key = item->baseItemRow;
        listed = !willNotBuy.VectorContains(key);
    }
    else if (!willOnlyBuy.empty())
    {
        unsigned int key = item->baseItemRow;
        listed = willOnlyBuy.VectorContains(key) == 1;
    }
    int price = GetSellPrice(item, count);
    bool ok;
    if ((money == -1 || money >= price) && (maxBuyPrice == -1 || maxBuyPrice >= price))
        ok = true;
    else
        ok = false;
    if (listed && ok)
        return 1;
    return 0;
}

// FUNCTION: 0x007EBDD0
int Store::ReadFields(CResGFF *gff, unsigned int *structRef, unsigned int flags)
{
    struct
    {
        unsigned char willNotBuy[0x14];
        unsigned char willOnlyBuy[0x14];
        unsigned char storeList[0x14];
    } lists;
    struct
    {
        union {
            unsigned int rejectedType;
            unsigned int onlyBuyIndex;
        };
        int success;
        union {
            unsigned int rejectedStruct;
            unsigned int acceptedType;
        };
        union {
            unsigned int *insertPosition;
            unsigned int itemStruct;
        };
        unsigned int acceptedStruct;
    } locals;

    CCObject::ReadFields(gff, structRef, flags);
    locals.success = 0;
    int v = gff->ReadFieldINT(structRef, "MarkDown", &locals.success, markDown.Get());
    markDown.Set(v);
    v = gff->ReadFieldINT(structRef, "MarkUp", &locals.success, markUp.Get());
    markUp.Set(v);
    v = money;
    money = gff->ReadFieldINT(structRef, "StoreGold", &locals.success, v);
    v = maxBuyPrice;
    maxBuyPrice = gff->ReadFieldINT(structRef, "MaxBuyPrice", &locals.success, v);
    if (gff->GetList(lists.willNotBuy, structRef, "WillNotBuy") == 1)
    {
        unsigned int i = 0;
        if (gff->GetListCount(lists.willNotBuy) > i)
        {
            do
            {
                gff->GetListElement(&locals.rejectedStruct, lists.willNotBuy, i);
                locals.rejectedType = gff->ReadFieldINT(&locals.rejectedStruct, "BaseItem", &locals.success, 0);
                willNotBuy.push_back(locals.rejectedType);
                ++i;
            } while (i < gff->GetListCount(lists.willNotBuy));
        }
    }
    if (gff->GetList(lists.willOnlyBuy, structRef, "WillOnlyBuy") == 1)
    {
        locals.onlyBuyIndex = 0;
        if (gff->GetListCount(lists.willOnlyBuy) > 0)
        {
            do
            {
                gff->GetListElement(&locals.acceptedStruct, lists.willOnlyBuy,
                                    (volatile unsigned int &)locals.onlyBuyIndex);
                int result = gff->ReadFieldINT(&locals.acceptedStruct, "BaseItem", &locals.success, 0);
                AppendList(willOnlyBuy, result, locals.acceptedType, locals.insertPosition);
                ++locals.onlyBuyIndex;
            } while (locals.onlyBuyIndex < gff->GetListCount(lists.willOnlyBuy));
        }
    }
    if ((flags & 9) != 9)
    {
        if (gff->GetList(lists.storeList, structRef, "StoreList") == 1)
        {
            unsigned int i = 0;
            if (gff->GetListCount(lists.storeList) > i)
            {
                ItemRepository **repository = inventory.GetValueAddress();
                do
                {
                    gff->GetListElement(&locals.itemStruct, lists.storeList, i);
                    (*repository)->LoadItemsFromTemplate(gff, reinterpret_cast<int>(&locals.itemStruct));
                    ++i;
                } while (i < gff->GetListCount(lists.storeList));
            }
        }
        (*inventory.GetValueAddress())->SetMaxInventorySize(-1);
    }
    return 1;
}

// FUNCTION: 0x007EC0B0
int Store::LoadFromStruct(void *saveStruct)
{
    register Gff4::BlockRef *block = (Gff4::BlockRef *)saveStruct;
    if (block->block != 0)
    {
        CCObject::LoadFromStruct(block);
        markDown.Set(ReadDword(block, Gff4::FieldId::SavegameStoreMarkDown, markDown.Get()));
        markUp.Set(ReadDword(block, Gff4::FieldId::SavegameStoreMarkUp, markUp.Get()));
        money = ReadDword(block, Gff4::FieldId::SavegameStoreGold, money);
        maxBuyPrice = ReadDword(block, Gff4::FieldId::SavegameStoreMaxBuyPrice, maxBuyPrice);

        Gff4::BlockRef notBuy;
        block->GetStructFieldRef(&notBuy, Gff4::FieldId::SavegameStoreWillNotBuy);
        if (notBuy.block != 0)
        {
            register unsigned int i = 0;
            unsigned int n = notBuy.GetListCount();
            if (n > 0)
            {
                do
                {
                    unsigned int v = notBuy.GetListElementDword(i);
                    willNotBuy.push_back(v);
                    i = i + 1;
                    n = notBuy.GetListCount();
                } while (i < n);
            }
        }

        Gff4::BlockRef onlyBuy;
        block->GetStructFieldRef(&onlyBuy, Gff4::FieldId::SavegameStoreWillOnlyBuy);
        if (onlyBuy.block != 0)
        {
            unsigned int i = 0;
            unsigned int n = onlyBuy.GetListCount();
            if (n > 0)
            {
                do
                {
                    unsigned int v = onlyBuy.GetListElementDword(i);
                    Append(willOnlyBuy, v);
                    i = i + 1;
                    n = onlyBuy.GetListCount();
                } while (i < n);
            }
        }

        ItemRepository **repository = inventory.GetValueAddress();
        (*repository)->LoadItemList(block, Gff4::FieldId::SavegameStoreItemList);
        (*repository)->SetMaxInventorySize(-1);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007EC2C0
bool Store::SellItem(CCCreature *creature, CCItem *item, int count)
{
    if (creature != 0 && item != 0)
    {
        if ((unsigned char)WillBuy(item, (int)creature, count))
        {
            InventoryFlagGuard guard(0x400);
            int price = GetSellPrice(item, count);
            unsigned int flag = item->storeFlag.Get();
            ItemMove removed = RemoveItemFromItsLocation(item, count);
            if (removed.success != 0)
            {
                if (flag == 1)
                    removed.item->storeFlag.Set(0);
                else
                    removed.item->storeFlag.Set(2);
                removed = ItemLocation::MoveItemFindingPlace(removed.item, inventory.Get());
                if (removed.success != 0)
                {
                    if (money != -1)
                        money = money - price;
                    SmartData::Attribute<Money *, SmartData::PointerMemberLookup> *purse =
                        &creature->inventory.Get()->money;
                    (*purse->GetValueAddress())->Add(price);
                    inventory.NotifyObservers();
                }
                else
                {
                    ItemLocation::MoveItemFindingPlace(removed.item, creature->inventory.Get());
                    removed.item->storeFlag.Set(flag);
                }
            }
            return *(bool *)&removed.success;
        }
    }
    return false;
}

// From src/Save/0x007EC600_SaveSchema_MakeSTO1Template.cpp
// FUNCTION: 0x007EC4F0
Store::Store(const Store &source)
    : CCObject(source), ItemPossessor(source), inventory(source.inventory), markUp(source.markUp),
      markDown(source.markDown), money(source.money), maxBuyPrice(source.maxBuyPrice), willNotBuy(source.willNotBuy),
      willOnlyBuy(source.willOnlyBuy)
{
}

// FUNCTION: 0x007EC600
unsigned int __cdecl SaveSchema::MakeSTO1Template(void *schema)
{
    Gff4::Template tmpl(0x314f5453);
    CCObject::SaveSchema_IdTagPosition(&tmpl, (int)schema);
    CCObject::SaveSchema_TemplateResRef(&tmpl, (int)schema);
    AddObjectEventScriptField(&tmpl, schema);
    AddField(&tmpl, 0x3f16, 5);
    AddField(&tmpl, 0x3f17, 5);
    AddField(&tmpl, 0x3f18, 5);
    AddField(&tmpl, 0x3f19, 5);
    AddField(&tmpl, 0x3f1a, 0x80000004);
    AddField(&tmpl, 0x3f1b, 0x80000004);
    ListItemLocation::AddSaveFieldsToSchema(&tmpl, (unsigned int)schema, 0x3f1c);
    return ((Gff4::RootedFile *)schema)->AddTemplate(&tmpl);
}

// FUNCTION: 0x007EC740
bool Store::HandleMessage_SellItemMessage(const ::SellItemMessage &message)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(message.creatureId);
    union {
        CCItem *item;
        ItemLocation *location;
    };
    item = g_clientExoApp->GetItemById(message.itemId);
    if (!creature || !item)
        return false;
    if (message.count <= 1 || item->IsStackable())
        return SellItem(creature, item, message.count);

    int group = item->stackingGroupId.Get();
    int count = 0;
    location = item->location;
    ItemIteratorHandle it((ItemLocation *)location);
    for (;; IteratorNext(it))
    {
        if (!IteratorValid(it))
            return true;
        CCItem *current = IteratorCurrent(it);
        if (current->stackingGroupId.Get() == group)
        {
            CCItem *sold = IteratorCurrent(it);
            if (!SellItem(creature, sold, 1))
                break;
            if (++count >= message.count)
                return true;
        }
    }
    return false;
}

// FUNCTION: 0x007EC8B0
bool Store::HandleMessage_CloseStoreMessage(const CloseStoreMessage &)
{
    ECBase::ECDynArray<CCItem *> bought(0), sold(0);
    int total;
    for (ItemIteratorHandle it(reinterpret_cast<ItemLocation *>(inventory.Get())); IteratorValid(it); IteratorNext(it))
    {
        if (IteratorCurrent(it)->storeFlag.Get() == 2)
        {
            CCItem *item = IteratorCurrent(it);
            sold.push_back(item);
        }
        IteratorCurrent(it)->storeFlag.Set(0);
    }
    ItemLocation *container = reinterpret_cast<ItemLocation *>(g_clientExoApp->GetParty()->inventory);
    for (ItemIteratorHandle it(container); IteratorValid(it); IteratorNext(it))
    {
        if (IteratorCurrent(it)->storeFlag.Get() == 1)
        {
            CCItem *item = IteratorCurrent(it);
            AppendItem(bought, item);
        }
        IteratorCurrent(it)->storeFlag.Set(0);
    }
    InventoryFlagGuard guard(6);
    if (EclipseGame::Get())
    {
        total = 0;
        for (unsigned i = 0; i < bought.size(); ++i)
        {
            int count = bought[i]->stackSize.Get();
            total += GetBuyPrice(bought[i], count);
            ECBase::ECString text;
            unsigned short baseItem = bought[i]->GetBaseItem();
            ECBase::ECString::Format(&text, L"%d/%d", bought[i]->stackSize.Get(), baseItem);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'IMCH', &text, 0);
        }
        if (total > 0)
        {
            ECBase::ECString text;
            ECBase::ECString::Format(&text, L"%d", total);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'IMON', &text, 0);
        }
    }
    for (unsigned i = 0; i < bought.size(); ++i)
    {
        RemoveItemFromItsLocation(bought[i], -1);
    }
    for (unsigned i = 0; i < bought.size(); ++i)
    {
        InventoryFlagGuard flag(16);
        ItemLocation *dest = g_clientExoApp->GetParty()->inventory;
        ItemLocation::AddItemTo(bought[i], dest);
    }
    for (unsigned i = 0; i < sold.size(); ++i)
    {
        RemoveItemFromItsLocation(sold[i], -1);
    }
    for (unsigned i = 0; i < sold.size(); ++i)
    {
        InventoryFlagGuard flag(16);
        ItemLocation::AddItemTo(sold[i], inventory.Get());
    }
    {
        ECBase::ECString name(L"Store");
        SmartData::TokenManager *manager = SmartData::TokenManager::Get();
        manager->ClearObject(manager->tokens.GetMemberId(&name));
    }
    return true;
}

// FUNCTION: 0x007ECF00
bool Store::BuyItem(CCCreature *creature, CCItem *item, int count)
{
    if (creature && item)
    {
        int price = GetBuyPrice(item, count);
        SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> *buyer = &creature->inventory;
        SmartData::Attribute<Money *, SmartData::PointerMemberLookup> *purse = &buyer->Get()->money;
        Money *wallet = purse->Get();
        if (price <= wallet->total.Get())
        {
            InventoryFlagGuard guard(0x404);
            unsigned int flag = item->storeFlag.Get();
            ItemMove removed = RemoveItemFromItsLocation(item, count);
            if (removed.success)
            {
                removed.item->infiniteStock.Set(false);
                if (flag == 2)
                    removed.item->storeFlag.Set(0);
                else
                    removed.item->storeFlag.Set(1);
                removed = ItemLocation::MoveItemFindingPlace(removed.item, buyer->Get());
                if (removed.success)
                {
                    if (money != -1)
                        money += price;
                    purse = &buyer->Get()->money;
                    (*purse->GetValueAddress())->Subtract(price);
                }
                else
                {
                    if (item->infiniteStock.Get())
                    {
                        removed.item->ForScript_DestroyObject(0);
                    }
                    else
                    {
                        removed.item->storeFlag.Set(flag);
                        ItemLocation::MoveItemFindingPlace(removed.item, inventory.Get());
                    }
                    Messages::Send(
                        &GUI::InvokeCallbackMessage(L"Store", L"Store.FlashFullOverlay", *removed.message.GetText()),
                        reinterpret_cast<Messages::MessageReceiver *>(g_clientExoApp->GetGUISystem()));
                }
            }
            return *(bool *)&removed.success;
        }
    }
    return false;
}

template <> inline SellItemHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Store::HandleMessage_SellItemMessage);
}

// FUNCTION: 0x007ED210
void Store::RegisterHandler_SellItemMessage()
{
    SellItemHandler *h = (SellItemHandler *)::operator new(0x10);
    if (h != 0)
    {
        h->SellItemHandler::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((SellItemMessage::GetType::s_guard & 1) == 0)
    {
        SellItemMessage::GetType::s_guard |= 1;
        SellItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SellItemMessage::s_classInfo, h);
}

template <> inline CloseStoreHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Store::HandleMessage_CloseStoreMessage);
}

// FUNCTION: 0x007ED270
void Store::RegisterHandler_CloseStoreMessage()
{
    CloseStoreHandler *h = (CloseStoreHandler *)::operator new(0x10);
    if (h != 0)
    {
        h->CloseStoreHandler::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((CloseStoreMessage::GetType::s_guard & 1) == 0)
    {
        CloseStoreMessage::GetType::s_guard |= 1;
        CloseStoreMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &CloseStoreMessage::s_classInfo, h);
}

// FUNCTION: 0x007ED2D0
Store *Store::Clone()
{
    return new Store(*this);
}

// FUNCTION: 0x007ED340
bool Store::HandleMessage_BuyItemMessage(const ::BuyItemMessage &message)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(message.creatureId);
    CCItem *item = g_clientExoApp->GetItemById(message.itemId);
    bool result = true;
    if (!creature || !item)
    {
        result = false;
    }
    else if (message.count > 1 && !item->IsStackable())
    {
        int group = item->stackingGroupId.Get();
        int count = 0;
        ItemIteratorHandle it((ItemLocation *)inventory.Get());
        for (;; IteratorNext(it))
        {
            if (!IteratorValid(it))
                break;
            CCItem *c = IteratorCurrent(it);
            if (c->stackingGroupId.Get() == group)
            {
                c = IteratorCurrent(it);
                if (c->infiniteStock.Get())
                {
                    while (count < message.count)
                    {
                        c = IteratorCurrent(it);
                        if (!BuyItem(creature, c, 1))
                        {
                            result = false;
                            break;
                        }
                        ++count;
                    }
                    break;
                }
                c = IteratorCurrent(it);
                if (!BuyItem(creature, c, 1))
                {
                    result = false;
                    break;
                }
                if (++count >= message.count)
                    break;
            }
        }
    }
    else
    {
        result = BuyItem(creature, item, message.count);
    }
    inventory.NotifyObservers();
    return result;
}

// FUNCTION: 0x007ED530 MessageFactoryRegistry::RegisterText<BuyItemMessage>

// FUNCTION: 0x007ED5F0 MessageFactoryRegistry::RegisterText<SellItemMessage>

// FUNCTION: 0x007ED6B0 MessageFactoryRegistry::RegisterText<CloseStoreMessage>

template <> inline BuyItemHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Store::HandleMessage_BuyItemMessage);
}

// FUNCTION: 0x007ED770
void Store::RegisterHandler_BuyItemMessage()
{
    BuyItemHandler *h = (BuyItemHandler *)::operator new(0x10);
    if (h != 0)
    {
        h->BuyItemHandler::MemberFunctionMessageHandler();
    }
    else
    {
        h = 0;
    }
    if ((BuyItemMessage::GetType::s_guard & 1) == 0)
    {
        BuyItemMessage::GetType::s_guard |= 1;
        BuyItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &BuyItemMessage::s_classInfo, h);
}

// FUNCTION: 0x007ED7D0 Store::Clone

// FUNCTION: 0x007ED7E0
void Store::RegisterMessageHandlers()
{
    Store *self = (Store *)MessageRegistry::Get();
    self->RegisterHandler_BuyItemMessage();
    self = (Store *)MessageRegistry::Get();
    self->RegisterHandler_SellItemMessage();
    self = (Store *)MessageRegistry::Get();
    self->RegisterHandler_OpenStoreMessage();
    self = (Store *)MessageRegistry::Get();
    self->RegisterHandler_CloseStoreMessage();
}

// FUNCTION: 0x007ED810
inline void Store::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        Store::RegisterMessageHandlers();
    }
}

extern const unsigned char DAT_00B59403;

// FUNCTION: 0x007ED830
Store::Store()
    : CCObject(DAT_00B59403, -1), inventory(static_cast<ItemRepository *>(0)), markUp(100), markDown(100), money(-1),
      maxBuyPrice(-1), willNotBuy(), willOnlyBuy()
{
    inventory.Set(new ItemRepository(CGameObject_data.Get()));
    AddNamedMember(L"Inventory", &inventory);
    AddNamedMember(L"MarkUp", &markUp);
    AddNamedMember(L"MarkDown", &markDown);

    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
    }

    MessageFactoryRegistry::Get()->RegisterText<BuyItemMessage>(L"BuyItemMessage");
    MessageFactoryRegistry::Get()->RegisterText<SellItemMessage>(L"SellItemMessage");
    MessageFactoryRegistry::Get()->RegisterText<CloseStoreMessage>(L"CloseStoreMessage");
}

// Slots of Store's tables that the exe fills with shared trivial bodies.
Store *Store::AsStore()
{
    return this;
}

int Store::vf1C0(int, int)
{
    return 0;
}

void Store::vf1C4()
{
}

// FUNCTION: 0x00AD3490 `dynamic initializer for 'DAT_00c38f74''
// FUNCTION: 0x00AD34C0 `dynamic initializer for 'DAT_00c38fac''
// FUNCTION: 0x00AD34F0 `dynamic initializer for 'DAT_00c38fe4''
// FUNCTION: 0x00AD3520 `dynamic initializer for 'DAT_00c3901c''
MapWithDescriptor DAT_00c38f74((LocString()));
MapWithDescriptor DAT_00c38fac((LocString()));
MapWithDescriptor DAT_00c38fe4((LocString()));
MapWithDescriptor DAT_00c3901c((LocString()));
// FUNCTION: 0x00AD8830 `dynamic atexit destructor for 'DAT_00c38f74''
// FUNCTION: 0x00AD8840 `dynamic atexit destructor for 'DAT_00c38fac''
// FUNCTION: 0x00AD8850 `dynamic atexit destructor for 'DAT_00c38fe4''
// FUNCTION: 0x00AD8860 `dynamic atexit destructor for 'DAT_00c3901c''
