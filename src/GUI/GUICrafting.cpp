// The original translation unit of the object 0x00725B30..0x007280B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "CountIngredientsMessage.h"
#include "ECBase/ECString.h"
#include "CraftItemMessage.h"
#include "Messages/DataStream.h"

Messages::ClassInfo CountIngredientsMessage::s_classInfo = {-1, 0};

unsigned int CountIngredientsMessage::GetType::s_guard;

Messages::ClassInfo CraftItemMessage::s_classInfo = {-1, 0};

unsigned int CraftItemMessage::GetType::s_guard;

#include "GUI/Ingredient.h"
#include "CResRef.h"
#include "ItemTemplate.h"
// Ingredient declares no destructor: the compiler-generated one (no vftable
// stores, as in the exe) is emitted here.

#include "GUI/GUICrafting.h"
#include "GUI/GUIScene.h"
#include "GUI/Recipe.h"
#include "AIMaster.h"
#include "Backpack.h"
#include "C2DASource.h"
#include "CCModule.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "CScriptEvent.h"
#include "Inventory.h"
#include "ItemLocation.h"
#include "LocString.h"
#include "MessageRegistry.h"
#include "ECBase/ECDynArray.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"
#include "Gff4/BlockRef.h"
#include "CClientOptions.h"
#include <windows.h>
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#include "GUI/ScaleformManager.h"
#include "GUI/HighlightInfo.h"
#include "GUI/TournamentScoreboardEntry.h"

Messages::ClassInfo GUI::GUICrafting::s_classInfo = {-1, 0};

extern CClientExoApp *g_clientExoApp;

extern CRules *g_rules;

// out of line in the exe (folded bodies 0x00640330 and 0x005DE880); OnShow's
// frame matches only with size's body in this unit
template <> __declspec(noinline) inline bool std::vector<SmartData::Attribute<int> >::empty() const
{
    return (_Myfirst == 0 ? 0 : (size_type)(_Mylast - _Myfirst)) == 0;
}

template <>
__declspec(noinline) inline std::vector<SmartData::Attribute<int> >::size_type std::vector<
    SmartData::Attribute<int> >::size() const
{
    return _Myfirst == 0 ? 0 : _Mylast - _Myfirst;
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICrafting, CountIngredientsMessage,
                                                        &GUI::GUICrafting::HandleMessage>
    CountIngredientsHandler;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICrafting, CraftItemMessage,
                                                        &GUI::GUICrafting::HandleMessage>
    CraftItemHandler;

template <> inline CountIngredientsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICrafting::HandleMessage_CountIngredientsMessage);
}

template <> inline CraftItemHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUICrafting::HandleMessage_CraftItemMessage);
}

// The array attributes' value address (folded out of line at 0x00403C70,
// this+0xC): the handler reads each array once per loop, so its body is in this
// unit.
template <>
__declspec(noinline) inline ECBase::ECDynArray<GUI::Recipe *> *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetValueAddress()
{
    return &this->value;
}

template <>
__declspec(noinline) inline ECBase::ECDynArray<GUI::Ingredient *> *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetValueAddress()
{
    return &this->value;
}

// From src/GUI/0x004CA960_Crc32.cpp
// Candidate for 0x004CA960 Crc32.

extern const unsigned int g_crc32Table[256];

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

namespace CharGen
{
extern wchar_t *s_rimNames[2];

extern unsigned s_rimCount;

void ReleaseRims();

} // namespace CharGen

// From src/Messaging/0x00725B30_CountIngredientsMessage_Create.cpp
// FUNCTION: 0x00725B30
void *CountIngredientsMessage::Create()
{
    return new CountIngredientsMessage();
}

// From src/Messaging/0x00725B90_CraftItemMessage_Create.cpp
// FUNCTION: 0x00725B90
void *CraftItemMessage::Create()
{
    return new CraftItemMessage();
}

// From src/Messaging/0x00725C10_CountIngredientsMessage_GetType.cpp
// FUNCTION: 0x00725C10
void *CountIngredientsMessage::GetType()
{
    if ((CountIngredientsMessage::GetType::s_guard & 1) == 0)
    {
        CountIngredientsMessage::GetType::s_guard = CountIngredientsMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00725C40_CountIngredientsMessage_Clone.cpp
// FUNCTION: 0x00725C40
void *CountIngredientsMessage::Clone()
{
    return new CountIngredientsMessage(*this);
}

// From src/Messaging/0x00725CB0_CountIngredientsMessage_InitType.cpp
// FUNCTION: 0x00725CB0
void CountIngredientsMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00725CD0_CountIngredientsMessage_GetName.cpp
// FUNCTION: 0x00725CD0
void *CountIngredientsMessage::GetName()
{
    static ECBase::ECString s_name(L"CountIngredientsMessage");
    return &s_name;
}

// From src/Messaging/0x00725D40_CraftItemMessage_GetType.cpp
// FUNCTION: 0x00725D40
void *CraftItemMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00725D70_CraftItemMessage_Clone.cpp
// FUNCTION: 0x00725D70
void *CraftItemMessage::Clone()
{
    return new CraftItemMessage(*this);
}

// From src/Messaging/0x00725DE0_CraftItemMessage_InitType.cpp
// FUNCTION: 0x00725DE0
void CraftItemMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00725E00_CraftItemMessage_GetName.cpp
// FUNCTION: 0x00725E00
void *CraftItemMessage::GetName()
{
    static ECBase::ECString s_name(L"CraftItemMessage");
    return &s_name;
}

// FUNCTION: 0x00725E70
GUI::Ingredient::Ingredient(const ECBase::ECString &name, int count)
    : name58(name), attr74((const ECBase::ECString &)ECBase::ECString()),
      attr9C((const ECBase::ECString &)ECBase::ECString()), attrC4(count), attrD4(0), nameE4()
{
    AddNamedMember(L"Name", &attr74);
    AddNamedMember(L"Icon", &attr9C);
    AddNamedMember(L"Need", &attrC4);
    AddNamedMember(L"Have", &attrD4);

    int abilityId;
    ECBase::ECString description;
    ItemTemplate::ReadDisplay(name, attr74.GetValueAddress(), attr9C.GetValueAddress(), &description, &abilityId);
}

// FUNCTION: 0x00726200 GUI::Ingredient::~Ingredient

// FUNCTION: 0x007262D0
bool GUI::GUICrafting::HandleMessage_CountIngredientsMessage(const ::CountIngredientsMessage &message)
{
    ItemLocation *inventory = g_clientExoApp->GetParty()->inventory->backpack.Get();
    if (!inventory)
        return false;

    for (unsigned i = 0; i < recipes.GetValueAddress()->InlineSize(); ++i)
    {
        Recipe *recipe = (*recipes.GetValueAddress())[i];
        recipe->a17C.Set(true);
        for (unsigned j = 0; j < recipe->list.GetValueAddress()->InlineSize(); ++j)
        {
            Ingredient *ingredient = (*recipe->list.GetValueAddress())[j];
            ingredient->attrD4.Set(inventory->CountByTag(ingredient->name58));
            if (ingredient->attrD4.Get() < ingredient->attrC4.Get())
                recipe->a17C.Set(false);
        }
    }
    return true;
}

// FUNCTION: 0x00726430
bool GUI::GUICrafting::HandleMessage_CraftItemMessage(const ::CraftItemMessage &message)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party->inventory != 0)
    {
        party->inventory->CraftRecipe(message.recipeId);
        {
            CScriptEvent *event = new CScriptEvent;
            event->type = 0x66;
            event->SetObject(0, message.objectId);
            int creator = -1;
            if (g_clientExoApp->GetModule() != 0)
            {
                CCModule *module = g_clientExoApp->GetModule();
                creator = module->CGameObject_data.Get();
            }
            event->creator = creator;
            AIMaster *ai = g_clientExoApp->aiMaster;
            ai->DeliverNow(creator, creator, 10, event);
        }
        HandleMessage_CountIngredientsMessage(CountIngredientsMessage());
        return true;
    }
    return false;
}

// FUNCTION: 0x00726560
void GUI::GUICrafting::RegisterHandler_CountIngredientsMessage()
{
    CountIngredientsHandler *h = new CountIngredientsHandler;
    if ((CountIngredientsMessage::GetType::s_guard & 1) == 0)
    {
        CountIngredientsMessage::GetType::s_guard |= 1;
        CountIngredientsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CountIngredientsMessage::s_classInfo, h);
}

// FUNCTION: 0x007265E0
void GUI::GUICrafting::RegisterHandler_CraftItemMessage()
{
    CraftItemHandler *h = new CraftItemHandler;
    if ((CraftItemMessage::GetType::s_guard & 1) == 0)
    {
        CraftItemMessage::GetType::s_guard |= 1;
        CraftItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CraftItemMessage::s_classInfo, h);
}

// FUNCTION: 0x00726660
void GUI::GUICrafting::RegisterMessageHandlers()
{
    GUI::GUICrafting *self = (GUI::GUICrafting *)MessageRegistry::Get();
    self->RegisterHandler_CountIngredientsMessage();
    self = (GUI::GUICrafting *)MessageRegistry::Get();
    self->RegisterHandler_CraftItemMessage();
}

// FUNCTION: 0x00726680 SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

namespace
{
template <class T> struct PointerArrayAccess
{
    static __forceinline void *Get(T *v, unsigned int i)
    {
        return SmartData::IndexedPointerObjectTraits<T>::GetAt(v, i);
    }
};

template <class E> struct PointerArrayAccess<ECBase::ECDynArray<E> >
{
    static __forceinline void *Get(ECBase::ECDynArray<E> *v, unsigned int i)
    {
        E *p = v->GetOrDefault(i);
        if (*p != 0)
            return static_cast<SmartData::IAttribute *>(*p);
        return (void *)0;
    }
};
} // namespace

template <class A> void *SmartData::IndexedPointerMemberLookup<A>::GetMemberName(A *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

template <class T> void *SmartData::PointerArrayMemberIteratorImpl<T>::GetValue()
{
    return PointerArrayAccess<T>::Get(view, index);
}

// FUNCTION: 0x00726700 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Ingredient *> >::GetMemberName

// FUNCTION: 0x00726780 SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007267A0 SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007267D0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> >::IsValid

// FUNCTION: 0x00726800 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> >::GetValue

// FUNCTION: 0x00726840 SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007268E0
template <> int SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe *> >::GetMemberId(void *name)
{
    return static_cast<ECBase::ECString *>(name)->WideToLongSigned();
}

// FUNCTION: 0x007268F0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe *> >::GetMemberName

// FUNCTION: 0x00726970 SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00726990 SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007269C0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe *> >::GetValue

template <>
inline SmartData::InternalStorage<ECBase::ECDynArray<GUI::Ingredient *> >::InternalStorage(
    const ECBase::ECDynArray<GUI::Ingredient *> &initialValue)
    : value(initialValue)
{
}

template <>
inline SmartData::InternalStorage<ECBase::ECDynArray<GUI::Recipe *> >::InternalStorage(
    const ECBase::ECDynArray<GUI::Recipe *> &initialValue)
    : value(initialValue)
{
}

// FUNCTION: 0x00726A40 SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00726AC0 SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x00726B00 SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// From src/GUI/0x0051F110_ReplaceDesignerTags.cpp
// CRules embeds an abbreviated C2DASource declaration.
namespace GUI
{
// FUNCTION: 0x00726B80
void ResetDynArray(int, ECBase::ECDynArray<HighlightInfo *> *array)
{
    *array = ECBase::ECDynArray<HighlightInfo *>(0);
}

} // namespace GUI

// From src/GUI/0x00A27970_SoftwareResample.cpp
// Candidate for 0x00A27970 SoftwareResample.

void __stdcall ResampleImage(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int mode);

// From src/GUI/0x0072B750_GUI_TournamentScoreboardEntry_TournamentScoreboardEntry.cpp

// FUNCTION: 0x00726BE0
GUI::Recipe::Recipe(int id, unsigned type, unsigned skill, void *name, void *product)
    : a58(id), a68(type), a78(skill), a88(*static_cast<const ECBase::ECString *>(name)),
      list(ECBase::ECDynArray<Ingredient *>(0)), aCC(*static_cast<const ECBase::ECString *>(product)),
      aF4(ECBase::ECString()), a11C(ECBase::ECString()), a144(ECBase::ECString()), a16C(0), a17C(false)
{
    AddNamedMember(L"ID", &a58);
    AddNamedMember(L"Type", &a68);
    AddNamedMember(L"Skill", &a78);
    AddNamedMember(L"Name", &a88);
    AddNamedMember(L"Ingredients", &list);
    AddNamedMember(L"ProductResRef", &aCC);
    AddNamedMember(L"ProductName", &aF4);
    AddNamedMember(L"ProductIcon", &a11C);
    AddNamedMember(L"ProductDescription", &a144);
    AddNamedMember(L"ProductAbilityID", &a16C);
    AddNamedMember(L"HaveAllIngredients", &a17C);

    ItemTemplate::ReadDisplay(*static_cast<const ECBase::ECString *>(product), aF4.GetValueAddress(),
                              a11C.GetValueAddress(), a144.GetValueAddress(), a16C.GetValueAddress());
}

// FUNCTION: 0x00727290
GUI::Recipe::~Recipe()
{
    list.GetValueAddress()->DestroyAll(false);
}

// FUNCTION: 0x007273C0
void GUI::Recipe::AddIngredient(void *name, void *count)
{
    Ingredient *ingredient = new Ingredient(*static_cast<const ECBase::ECString *>(name), reinterpret_cast<int>(count));
    list.GetValueAddress()->push_back(ingredient);
}

// FUNCTION: 0x00727470
GUI::GUICrafting::~GUICrafting()
{
    recipes.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x00727540 GUI::GUICrafting::GetClassInfo

// FUNCTION: 0x00727570 GUI::GUICrafting::RegisterClass

// FUNCTION: 0x007275C0 SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00727640
GUI::GUICrafting::GUICrafting(const GUICrafting &src)
    : GUIScene(src), GUICrafting_data(src.GUICrafting_data), recipes(src.recipes)
{
}

// FUNCTION: 0x007276E0
void GUI::GUICrafting::OnShow()
{
    GUICrafting *self = this;
    CCParty *party = g_clientExoApp->GetParty();
    if (party->inventory != 0)
    {
        ECBase::ECDynArray<SmartData::Attribute<int> > *known = party->inventory->craftingRecipes.GetValueAddress();
        C2DASource *table;
        if (!known->empty() && (table = g_rules->gdaStore->FindTable(0x90)) != 0)
        {
            unsigned int i = 0;
            if (known->size() > 0)
            {
                do
                {
                    {
                        int rowId = (*known)[i].Get();
                        ECBase::ECString name;
                        int nameId = 0;
                        int type = 0;
                        int skill = 0;
                        ECBase::ECString ingredient1;
                        ECBase::ECString ingredient2;
                        ECBase::ECString ingredient3;
                        ECBase::ECString ingredient4;
                        ECBase::ECString product;
                        int count1 = 0;
                        int count2 = 0;
                        int count3 = 0;
                        int count4 = 0;
                        table->GetIntByRowId(rowId, 0x406341be, &nameId);
                        if (nameId != 0)
                        {
                            name = *LocString(nameId).GetText();
                        }
                        else
                        {
                            table->GetStringByRowId(rowId, 0xb49ca166, &name);
                            name = L"?" + name;
                        }
                        table->GetIntByRowId(rowId, 0x12a02374, &type);
                        table->GetIntByRowId(rowId, 0xe436d882, &skill);
                        table->GetStringByRowId(rowId, 0xaa61c415, &ingredient1);
                        table->GetStringByRowId(rowId, 0x814c97d6, &ingredient2);
                        table->GetStringByRowId(rowId, 0x9857a697, &ingredient3);
                        table->GetStringByRowId(rowId, 0xd7163050, &ingredient4);
                        table->GetIntByRowId(rowId, 0xf0bbe6cd, &count1);
                        table->GetIntByRowId(rowId, 0xdb96b50e, &count2);
                        table->GetIntByRowId(rowId, 0xc28d844f, &count3);
                        table->GetIntByRowId(rowId, 0x8dcc1288, &count4);
                        table->GetStringByRowId(rowId, 0x781ea8e1, &product);
                        if (type != 0)
                        {
                            Recipe *r = new Recipe(
                                rowId, type, skill, &name,
                                (void *)&static_cast<const ECBase::ECString &>(product.Left(product.size() - 4)));
                            if (count1 > 0)
                                r->AddIngredient(&ingredient1, (void *)count1);
                            if (count2 > 0)
                                r->AddIngredient(&ingredient2, (void *)count2);
                            if (count3 > 0)
                                r->AddIngredient(&ingredient3, (void *)count3);
                            if (count4 > 0)
                                r->AddIngredient(&ingredient4, (void *)count4);
                            ECBase::ECDynArray<Recipe *> *list = self->recipes.GetValueAddress();
                            list->push_back(r);
                        }
                    }
                    ++i;
                } while (i < known->size());
            }
        }
        self->HandleMessage_CountIngredientsMessage(CountIngredientsMessage());
        self->GUIScene::OnShow();
    }
}

// FUNCTION: 0x00727BF0
void GUI::GUICrafting::Close()
{
    GUI::GUIScene::Close();
    recipes.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x00727C10
SmartData::SmartObject *GUI::GUICrafting::Clone()
{
    return new GUICrafting(*this);
}

// FUNCTION: 0x00727CA0 MessageFactoryRegistry::RegisterText<CountIngredientsMessage>

// FUNCTION: 0x00727D60 MessageFactoryRegistry::RegisterText<CraftItemMessage>

// FUNCTION: 0x00727E20
GUI::GUICrafting::GUICrafting()
    : GUIScene(L"Crafting", L"Crafting", 3, 8, 0), GUICrafting_data(0u), recipes(ECBase::ECDynArray<Recipe *>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUICrafting", this);
    AddNamedMember(L"Skill", &GUICrafting_data);
    AddNamedMember(L"Recipes", &recipes);
    MessageFactoryRegistry::Get()->RegisterText<CountIngredientsMessage>(L"CountIngredientsMessage");
    MessageFactoryRegistry::Get()->RegisterText<CraftItemMessage>(L"CraftItemMessage");
}

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
