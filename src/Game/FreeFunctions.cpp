// The original translation unit of the object 0x0075AD40..0x0075BC40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "CClientExoApp.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "AnimBaseWield.h"
#include "EffectGUIInfo.h"
#include "Ability.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCArea.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "SubActions.h"
#include "CAppearance.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "TintBlock.h"
#include <xmmintrin.h>
#include <math.h>

class CCParty;

#include "Journal.h"
#include <algorithm>
#include <new>
#include <string.h>
#include <vector>
#include "LocString.h"
#include "TlkString.h"
#include "JournalEntry.h"
#include "PlotGroup.h"
#include "CodexGroup.h"
#include "CodexEntry.h"
#include "ChanterBoard.h"
#include "ChanterEntry.h"
#include "PlotTip.h"
#include "ConversationRecord.h"
#include "ConversationLine.h"
#include "PlotDestinationMap.h"
#include "PlotManager.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CCModule.h"
#include "CClientOptions.h"
#include "CRules.h"
#include "C2DASource.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "Notifications.h"
#include "Gff4/Template.h"
#include "Gff4/RootedFile.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "AcceptChantersQuestMessage.h"
#include "ClearChanterBoardMessage.h"
#include "MarkAllCodexAsReadMessage.h"
#include "MarkCodexAsReadMessage.h"
#include "SetActiveQuestMessage.h"
#include "Map.h"
#include "Gff4/BlockRef.h"

extern "C" void _ReadBarrier(void);

extern "C" void _ReadWriteBarrier(void);

#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo();

extern CClientExoApp *g_clientExoApp;

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

extern ECBase::ECString g_emptyString;

// Out-of-line STL/container instantiations present in DAOrigins.exe.
// Keep these GetValueAddress bodies unseen here (emitted by src/Data/Attribute.cpp) so VC8 does not CSE calls.
template <> ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress();

template <>
ECBase::ECDynArray<JournalEntry *> *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                                                         SmartData::IndexedPointerMemberLookup>::GetValueAddress();

template <>
ECBase::ECDynArray<ConversationRecord *> *SmartData::Attribute<
    ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::GetValueAddress();

template __declspec(noinline) std::vector<CodexGroup *>::size_type std::vector<CodexGroup *>::size() const;

template __declspec(noinline) std::vector<CodexEntry *>::size_type std::vector<CodexEntry *>::size() const;

template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() const throw()
{
    return this->value;
}

template <>
inline __declspec(noinline) ECBase::ECDynArray<CodexEntry *> *SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *> >::GetValueAddress()
{
    return &this->value;
}

struct CodexEntryNameLess
{
    char unused;
    CodexEntryNameLess() : unused(0)
    {
    }
    bool operator()(CodexEntry *const &a, CodexEntry *const &b) const;
};

__forceinline bool CodexEntryNameLess::operator()(CodexEntry *const &a, CodexEntry *const &b) const
{
    const ECBase::ECString &y = *b->resRef.GetValueAddress();
    const ECBase::ECString &x = *a->resRef.GetValueAddress();
    return x < y;
}

template __declspec(noinline) void std::_Sort<CodexEntry **, int, CodexEntryNameLess>(CodexEntry **, CodexEntry **, int,
                                                                                      CodexEntryNameLess);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, AcceptChantersQuestMessage, &Journal::HandleMessage>
    AcceptChantersQuestHandler;

template <> inline AcceptChantersQuestHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_AcceptChantersQuestMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, MarkAllCodexAsReadMessage, &Journal::HandleMessage>
    MarkAllCodexAsReadHandler;

template <> inline MarkAllCodexAsReadHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_MarkAllCodexAsReadMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, MarkCodexAsReadMessage, &Journal::HandleMessage>
    MarkCodexAsReadHandler;

template <> inline MarkCodexAsReadHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_MarkCodexAsReadMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, ClearChanterBoardMessage, &Journal::HandleMessage>
    ClearChanterBoardHandler;

template <> inline ClearChanterBoardHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_ClearChanterBoardMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, SetActiveQuestMessage, &Journal::HandleMessage>
    SetActiveQuestHandler;

template <> inline SetActiveQuestHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_SetActiveQuestMessage);
}

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

static __forceinline void RegisterTokenObject(const ECBase::ECString &name, Journal *object)
{
    SmartData::TokenManager *t = SmartData::TokenManager::Get();
    unsigned int key = Crc32Wide(name.c_str(), (int)name.size());
    t->SetObject(key, object);
    static_cast<SmartData::IAttribute *>(&t->tokens)->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

static __forceinline void RegisterNamedMember(Journal *self, const ECBase::ECString &name, SmartData::IAttribute *attr)
{
    unsigned int h = Crc32Wide(name.c_str(), (int)name.size());
    static_cast<SmartData::IAttribute *>(self)->AddMember(h, attr);
    static_cast<SmartData::IAttribute *>(self)->SetMemberName(const_cast<ECBase::ECString *>(&name), h);
}

static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int hash =
        static_cast<SmartData::IAttribute *>(&tm->tokens)->GetMemberId(const_cast<ECBase::ECString *>(&name));
    tm->ClearObject(hash);
}

static __forceinline void AppendConversationLine(ECBase::ECDynArray<ConversationRecord *> *arr, ConversationLine *line)
{
    ConversationRecord **p;
    unsigned int m;
    if (arr->RawFirst() == 0 || (m = static_cast<unsigned int>(arr->RawLast() - arr->RawFirst())) == 0)
    {
        p = &ECBase::ECDynArray<ConversationRecord *>::s_default;
    }
    else
    {
        if (m <= 0)
        {
            _invalid_parameter_noinfo();
        }
        p = arr->RawFirst();
    }
    ECBase::ECDynArray<ConversationLine *> *vec = (*p)->attr.GetValueAddress();
    vec->push_back(line);
}

template <class Attr> static __forceinline void AppendCodexEntry(Attr &attr, CodexEntry *entry)
{
    CodexEntry *saved = entry;
    ECBase::ECDynArray<CodexEntry *> *array = attr.GetValueAddress();
    if (array->InlineSize() < array->capacity())
    {
        CodexEntry **dest = array->RawLast();
        *dest = saved;
        array->RawLastRef() = dest + 1;
    }
    else
    {
        array->insert(array->end(), entry);
    }
    attr.NotifyObservers();
}

static __forceinline ECBase::ECDynArray<ConversationRecord *> *InsertConversationRecord(Journal *self,
                                                                                        ConversationRecord *r)
{
    ECBase::ECDynArray<ConversationRecord *> *a = self->conversations.GetValueAddress();
    a->InsertAt(r, 0);
    return a;
}

template <class T> struct ArrayBounds
{
    T *first;
    T *last;
    __forceinline ArrayBounds(const ArrayBounds &other) : first(other.first)
    {
        if (first)
            last = other.last;
    }
};

// From src/Game/0x0064A500_Commands_Start.cpp
class CommandTarget
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2(void *a, void *b);
    virtual void Slot3(int a);
};

class Commands
{
  public:
    char pad0[0x6c];
    CommandTarget *target;

    int Start(void *a, void *b);
    void End(int a);
};

// FUNCTION: 0x0064A500
int Commands::Start(void *a, void *b)
{
    return target->Slot2(a, b);
}

// From src/Game/0x0064A510_Commands_End.cpp
// FUNCTION: 0x0064A510
void Commands::End(int a)
{
    target->Slot3(a);
}

// From src/Game/0x0069F330_ClampReach60.cpp
// FUNCTION: 0x0069F330
extern const float DAT_00ADEF18;

float CCCreature::ClampReach60(float value)
{
    double d;
    if (!(value < 60.0))
        d = DAT_00ADEF18;
    else
        d = value;
    return (float)d;
}

// From src/Game/0x006A0FA0_ApplyFacialHairColor.cpp
// Candidate for 0x006A0FA0 ApplyFacialHairColor.

// FUNCTION: 0x006A0FA0
void __cdecl ApplyFacialHairColor(void *creature, void *model, void *name, void *block)
{
    static ECBase::ECString s_facialHairColourParamName(L"g_vFacialHairColour");
    Graphics::IRenderableNode *node = static_cast<AnimBase *>(model)->modelLods->currentModel->FindRenderableNodeByName(
        static_cast<const ECBase::ECString *>(name));
    if (node != 0)
    {
        void *v = static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
                      ->GetVector4Parameter((void *)&s_facialHairColourParamName);
        if (v != 0)
        {
            ((Math::VectorUA4f *)v)->Math::VectorUA4f::VectorUA4f(&static_cast<TintBlock *>(block)->Colour(3));
            return;
        }
        static_cast<Graphics::MaterialObjectInstance *>(node->GetMaterialInstance())
            ->SetParameter(s_facialHairColourParamName, static_cast<TintBlock *>(block)->Colour(3), false);
    }
}

// From src/Game/0x006A1090_FindEquipmentPartNode.cpp
// Built at startup (0x00AD1310).
static ECBase::ECString s_chestNodeNames[3] = {L"ArmorM1", L"RobeM1", "ClothesM1"};

// FUNCTION: 0x006A1090
Graphics::IRenderableNode *FindEquipmentPartNode(CAppearance *app, AnimBase *obj, unsigned char part)
{
    ECBase::ECString name;
    Graphics::IRenderableNode *node = 0;
    if (obj != 0 && obj->modelLods->currentModel != 0)
    {
        app->EquipmentPartName(&name, part);
        if (name.size() != 0)
        {
            if (((ECBase::ECString *)&name)->operator==(L"<chest>"))
            {
                ECBase::ECString *p = s_chestNodeNames;
                unsigned i = 0;
                do
                {
                    node = obj->modelLods->currentModel->FindRenderableNodeByName(p);
                    if (node != 0)
                        break;
                    i += 0x1c;
                    p += 1;
                } while (i < 0x54);
            }
            else
            {
                node = obj->modelLods->currentModel->FindRenderableNodeByName(&name);
            }
        }
    }
    return node;
}

// From src/Game/0x006A1240_LoadWeaponAndApplyTint.cpp
// FUNCTION: 0x006A1240
bool __cdecl LoadWeaponAndApplyTint(void *animBase, void *a2, void *tint, int slot, void *a5, void *a6)
{
    bool r = false;
    if (animBase != 0 && (((AnimBaseWield *)animBase)->flags & 2) != 0)
    {
        r = ((AnimBaseWield *)animBase)->LoadWeapon(a2, slot, a5, a5, a6);
        if (r == true)
        {
            ((AnimBaseWield *)animBase)->ApplyWeaponTint(tint, slot);
        }
    }
    return r;
}

// FUNCTION: 0x006AD2A0
EffectGUIInfo *__cdecl FindInListByAttribute0x58(int id, ECBase::ECDynArray<EffectGUIInfo *> *list)
{
    for (unsigned i = 0; i < list->size(); ++i)
    {
        if ((*list)[i]->a58.Get() == id)
            return (*list)[i];
    }
    return 0;
}

// From src/Game/0x0073D540_RandomSymmetric.cpp
// Candidate for 0x0073D540 RandomSymmetric. Check: python tools/daocheck.py
// <this file>

unsigned int g_randomSymmetricSeed;

// FUNCTION: 0x0073D540
int RandomSymmetric(int n)
{
    g_randomSymmetricSeed = g_randomSymmetricSeed * 0x343fd + 0x269ec3;
    int r = (int)((g_randomSymmetricSeed >> 0x10) & 0x7fff);
    return r % (n * 2) - n;
}

// From src/Game/0x0075AA50_Ability_Ability.cpp
// FUNCTION: 0x0075AA50
Ability::~Ability()
{
}

// From src/Game/0x0075AD40_Ability_Ability.cpp

template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &value) throw() : InternalStorage<int>(value)
{
}

// FUNCTION: 0x0075AD40
Ability::Ability()
    : abilityId(0u), m068(0u), m078(0u), m088(0u), m098(false), m0A8(ECBase::ECString()), m0D0(ECBase::ECString()),
      m0F8(0u), m108(0u), m118(0.0f), m128(0.0f), m138(0.0f), m148(0.0f), m158((Ability *)0), m168(-1), m178(0),
      m188(-1), m198(-1), m1A8(0), type(-1), m1C8(-1), m1D8(-1), m1E8(-1), m1F8(0)
{
    AddNamedMember(L"ID", &abilityId);
    AddNamedMember(L"AbilityType", &m068);
    AddNamedMember(L"UseType", &m078);
    AddNamedMember(L"ShowInChargen", &m088);
    AddNamedMember(L"RequiresCombatTraining", &m098);
    AddNamedMember(L"Name", &m0A8);
    AddNamedMember(L"Icon", &m0D0);
    AddNamedMember(L"Conditions", &m0F8);
    AddNamedMember(L"ConditionMode", &m108);
    AddNamedMember(L"Cooldown", &m118);
    AddNamedMember(L"Cost", &m128);
    AddNamedMember(L"CostUpkeep", &m138);
    AddNamedMember(L"CostPerHit", &m148);
    AddNamedMember(L"PrereqAbility", &m158);
    AddNamedMember(L"PrereqAbilityID", &m168);
    AddNamedMember(L"PrereqLevel", &m178);
    AddNamedMember(L"PrereqAttributeID", &m188);
    AddNamedMember(L"PrereqAttributeValue", &m198);
    AddNamedMember(L"Speed", &m1A8);
    AddNamedMember(L"GUIType", &type);
    AddNamedMember(L"NameStrRef", &m1C8);
    if (false)
    {
        ECBase::ECString(L"unused");
    }
    AddNamedMember(L"DescStrRef", &m1D8);
    AddNamedMember(L"TooltipStrRef", &m1E8);
    AddNamedMember(L"Rank", &m1F8);
}

// FUNCTION: 0x0075BC10
ECBase::ECString Journal::GetStoryPlotResRef()
{
    return storyPlot;
}
