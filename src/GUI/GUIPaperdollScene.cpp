// The original translation unit of the object 0x007B1650..0x007C1550 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "Math/MathEpsilon.h"
#include "GUI/GUIPaperdoll.h"
#include "AnimModelLods.h"
#include "CClientExoApp.h"
#include "GameModeController.h"
#include "LodManager.h"
#include "PortraitSettings.h"

extern LodManager g_lodManager;

extern CClientExoApp *g_clientExoApp;

ECBase::ECString g_paperCreatureTag(L"paperdoll"); // the paperdoll creatures' tag, built at startup (0x00AD2E70)

namespace GraphicsStructures
{
class Object;

} // namespace GraphicsStructures

namespace GUI
{
void CopyEquipmentToPaperCreature(GraphicsStructures::Object *, GraphicsStructures::Object *, CCCreature *);

} // namespace GUI
using GUI::GUIPaperdoll;

typedef GUI::GUIPaperdoll::CommandCreateCreature CommandCreateCreature;

__forceinline Graphics::IBaseObject *PaperdollModel(CCObject *c)
{
    void *p = c->CCObject::GetCurrentModel();
    return (Graphics::IBaseObject *)((p ? (char *)p - 8 : 0) + 8);
}

__forceinline void SetPlaceXYZVal(Graphics::IBaseObject *m, const Math::Vector4f &pos)
{
    m->SetPlaceXYZ(&pos.x);
}

// Asks Math/VectorUA4f.h and GUI/HeadPreset.h for the constructors that leave a vector unwritten.
#include "AnimBaseWield.h"
#include "CameraRig.h"
#include "CCModule.h"
#include "CCWayPoint.h"
#include "CharGenAssignAbilityMessage.h"
#include "CharGenAssignAttributeMessage.h"
#include "CharGenSelectBackgroundMessage.h"
#include "CharGenSelectClassMessage.h"
#include "CharGenSelectGenderMessage.h"
#include "CharGenSelectRaceMessage.h"
#include "EclipseGame.h"
#include "EquipmentChangedMessage.h"
#include "Gff4/FieldIds.h"
#include "GraphicsStructures/SceneCamera.h"
#include "GUI/CharGenMorphConfig.h"
#include "GUI/ComposeMorphTask.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUICharGen.h"
#include "GuiMovie.h"
#include "LoadSeededCharactersMessage.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Multithreading/ThreadManager.h"
#include "PortraitRenderer.h"
#include "Renderer/Renderer.h"
#include "RotatePaperdollCameraMessage.h"
#include "RotatePaperdollLeftMessage.h"
#include "RotatePaperdollRightMessage.h"
#include "SaveGame.h"
#include "SetCameraPresetMessage.h"
#include "SharedCharacterStage.h"
#include "SmartData/TokenManager.h"
#include "TexManager/TextureManager.h"
#include "UpdatePaperDollFromSeededCharacterMessage.h"
#include "UpdatePortraitMessage.h"
#include "VfxManager.h"
#include "WideStringStream.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "Gff4/FlatListRef.h"
#include "Gff4/FlatRef.h"
#include "Gff4/TemplateView.h"
#include "CharGen.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Messages/DataStream.h"
#include <windows.h>

extern "C" void _ReadBarrier();

#pragma intrinsic(_ReadBarrier)

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

extern CRules *g_rules;

extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECString g_paperCreatureTag;

// GUIPaperdollScene tuning constants in .rdata (0x00B217DC..0x00B217EC; 0x00B217E8 is s_initialCameraPitch in
// GUIPaperdoll.cpp and 0x00B217F0 is _EPSILON). External linkage keeps the non-COMDAT .rdata block intact as in
// DAOrigins.exe.
extern const float kPaperdollGravity = -9.8f;           // 0x00B217DC
extern const float kPaperdollMinCameraPitch = -60.0f;   // 0x00B217E0
extern const float kPaperdollMaxCameraPitch = 10.0f;    // 0x00B217E4
extern const float kPaperdollCameraBlendSeconds = 4.0f; // 0x00B217EC

const float GUI::GUIPaperdoll::s_morphWeightThreshold = 0.001f;

Multithreading::SynchSafePointer<GraphicsStructures::Morph> GUI::GUIPaperdoll::s_pendingHeadMorph(0);

ECBase::ECDynArray<CCCreature *> g_paperdollCreatures(0);

Map<unsigned int, Multithreading::SynchSafePointer<GraphicsStructures::Morph> > g_paperdollHeadMorphByCreature(
    Multithreading::SynchSafePointer<GraphicsStructures::Morph>(0));

Messages::ClassInfo EquipmentChangedMessage::s_classInfo = {-1, 0};
unsigned int EquipmentChangedMessage::GetType::s_guard;

Messages::ClassInfo SetCameraPresetMessage::s_classInfo = {-1, 0};
unsigned int SetCameraPresetMessage::GetType::s_guard;

extern const unsigned int DAT_00AF046C;

typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    PaperCreatureAttribute;

// The exe sets the paper creature through the attribute's vftable.
static __forceinline void SetPaperCreature(PaperCreatureAttribute &attribute, CCCreature *creature)
{
    attribute.Set(creature);
}

namespace CharGen
{
wchar_t *s_rimNames[2] = {L"chargen.rim", L"chargentexturepack.gpu.rim"};
unsigned int s_rimCount = 2;
} // namespace CharGen

// The resource manager's pointer APIs receive a string for the duration of the
// call.
static __forceinline ECBase::ECString *RimNameArgument(const ECBase::ECString &name)
{
    return const_cast<ECBase::ECString *>(&name);
}
inline Messages::Private::MessageHandler::MessageHandler()
{
}

template <>
ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::ECDynArray(const ECBase::ECDynArray<GUI::HeadPreset::ModelWeight> &);

static __forceinline const ECBase::ECString *AsECStringPtr(const ECBase::ECString &s)
{
    return &s;
}

struct ClearColorInit : Renderer::ClearColor
{
    __forceinline ClearColorInit(float r_, float g_, float b_, float a_)
    {
        r = r_;
        g = g_;
        b = b_;
        a = a_;
    }
};

static __forceinline const wchar_t *FindAliasCStr(const ECBase::ECString &key)
{
    return ECFileAccess::Aliases::Get()->Find(key).c_str();
}

static __forceinline GUI::GUIPaperdoll::Command *&CommandAt0(ECBase::ECDynArray<GUI::GUIPaperdoll::Command *> &cmds)
{
    if (cmds.RawFirst() == 0 || cmds.InlineSize() == 0)
        return ECBase::ECDynArray<GUI::GUIPaperdoll::Command *>::s_default;
    if (!(cmds.InlineSize() > 0))
        _invalid_parameter_noinfo();
    return *cmds.RawFirst();
}

// The token object of that name is cleared: the name is the caller's temporary.
static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

// The morph material's part and parameter names are the caller's temporaries
// (the parameter is built first).
static __forceinline void SetEyebrowWeight(GUI::GUIPaperdoll *doll, const ECBase::ECString &part,
                                           const ECBase::ECString &parameter, float value)
{
    doll->SetMorphMaterialFloat(part, parameter, (unsigned)doll->eyebrows, value);
}

static __forceinline void CopyQuat(Quaternion *d, const Quaternion *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __forceinline Vector3 *QuaternionGetXAxis(Quaternion &q, Vector3 *out)
{
    return q.GetXAxis(out);
}

static __forceinline int RandMod(int n)
{
    return rand() % n;
}

static __forceinline unsigned int RandModU(unsigned int n)
{
    return (unsigned int)rand() % n;
}

static __forceinline const ECBase::ECString *CameraNamePtr(const ECBase::ECString &name)
{
    return &name;
}

static __forceinline void SetRendererFlag7C(Renderer::Renderer *r, bool enabled)
{
    r->flag7C = enabled;
}

static __forceinline void SetSceneRenderer(Graphics::ISceneInstance *s, Renderer::Renderer *r)
{
    s->offscreenTarget = r;
}

static __forceinline const wchar_t *FolderCStr(const CClientExoApp *app)
{
    const SaveGame &sg = *app->saveGame;
    return sg.characterFolderName.c_str();
}

static __forceinline void SetPaperdollSceneFlag8C(GUI::GUIPaperdoll *p, bool b)
{
    Graphics::ISceneInstance *s = p->p84;
    s->forceSeparateAlphaBlend = b;
}

static __forceinline CAppearance *GetCreatureAppearance(CCCreature *c)
{
    return c->appearance;
}

static __forceinline void SetAppearanceMorph(CAppearance *a, const Multithreading::SynchSafePointer<void> &m)
{
    a->morphRef = m;
}

static __forceinline SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> *GetCreatureStats(
    CCCreature *c)
{
    return &c->stats;
}

static __forceinline CCCreature *&PaperdollCreatureAt(unsigned int i)
{
    if (i < g_paperdollCreatures.size())
        return g_paperdollCreatures.ElementAt(i);
    return ECBase::ECDynArray<CCCreature *>::s_default;
}

template __declspec(noinline) CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int);

// Explicit construction keeps the temporary's address independent of the
// constructor return value.
class ScopedPathString
{
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];

  public:
    __forceinline ScopedPathString(const wchar_t *path)
    {
        get().ECString::ECString(path);
    }
    __forceinline ~ScopedPathString()
    {
        get().~ECString();
    }
    __forceinline ECBase::ECString &get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }
};

template <class T> static __forceinline void RegisterTokenObject(const ECBase::ECString &name, T *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned hash = Crc32Wide((void *)name.c_str(), (int)name.size());
    tm->SetObject(hash, object);
    tm->tokens.SetMemberName((void *)&name, hash);
}

typedef ECBase::ECList<ECFileAccess::DirectoryEntry> DirectoryList;

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}

template <>
inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}

template <> inline __declspec(noinline) ECFileAccess::DirectoryEntry *DirectoryList::front(Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

template <> inline __declspec(noinline) ECFileAccess::DirectoryEntry *DirectoryList::GetNext(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

template __declspec(noinline) std::list<ECFileAccess::DirectoryEntry>::size_type std::list<
    ECFileAccess::DirectoryEntry>::size() const;

namespace ECFileAccess
{
bool FindFiles(const ECBase::ECString &directory, const ECBase::ECString &pattern, DirectoryList &files, bool sort);

} // namespace ECFileAccess
static __forceinline void AddSeededSource(const ECBase::ECString &name)
{
    ECResMan::Manager()->AddSource(&name, false, 40000, 0, 0, 1, 0);
}

typedef GUI::GUIPaperdoll::CharData SeededCharacter;

static __forceinline void AppendCharacter(ECBase::ECDynArray<SeededCharacter *> &characters, SeededCharacter *character)
{
    characters.push_back(character);
}

#include "ECResMan/ReadRequest.h"
#include "LockerUploadRequest.h"
#include "OnlineFeatures.h"
#include "PopupData.h"

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

#include "GraphicsStructures/ObjectNodeEmitter.h"
static __forceinline GraphicsStructures::Object *GetEffectObject(CCVisualEffect *effect)
{
    return static_cast<GraphicsStructures::Object *>(
        static_cast<Graphics::IBaseObject *>(effect->CCObject::GetCurrentModel()));
}

template __declspec(noinline) void std::vector<CCVisualEffect *>::resize(unsigned int);

#include "CCItem.h"
#include "CreatureProperty.h"
#include "ItemIteratorHandle.h"
#include <tinyxml.h>

static __forceinline CCCreature *GetHeroCreature(CClientExoApp *app)
{
    return app->GetCreatureById(app->GetParty()->GetHero());
}

static __forceinline C2DASource *FindTableByNameRef(GdaStore *store, const ECBase::ECString &name)
{
    return store->FindTableByName(const_cast<ECBase::ECString *>(&name));
}

static __forceinline float GetPropTotal(CreatureProperties *props, unsigned int id)
{
    if (id < 1000 && id < props->size() && *props->GetOrDefault(id))
    {
        return (*props->GetProperty(id))->GetTotal();
    }
    return 0.0f;
}

static __forceinline float GetPropCurrent(CreatureProperties *props, unsigned int id)
{
    if (id < 1000 && id < props->size() && *props->GetOrDefault(id))
    {
        return (*props->GetProperty(id))->GetCurrent();
    }
    return 0.0f;
}

static __forceinline bool MatchesStoredId(unsigned int index, const unsigned int &id, unsigned int count,
                                          ECBase::ECDynArray<unsigned int> &ids)
{
    const unsigned int &stored = index < count ? ids.ElementAt(index) : ECBase::ECDynArray<unsigned int>::s_default;
    return id == stored;
}

namespace GUI
{
class GUIPaperdoll;

void __fastcall WriteHeroStatsXml(GUIPaperdoll *paperdoll);

} // namespace GUI
static __forceinline void WriteAbilityList(TiXmlElement *root, CCCreatureStats *stats, int abilityType,
                                           const char *listName, const char *entryName)
{
    TiXmlElement *list = new TiXmlElement(listName);
    root->LinkEndChild(list);
    AbilityList *abilities = static_cast<AbilityList *>(stats->GetAbilityVector(abilityType));
    for (unsigned int i = 0; i < abilities->size(); ++i)
    {
        int id = 0;
        ECBase::ECString label;
        g_rules->GetInt(1, *abilities->GetOrDefault(i), 0x66fbc936, &id);
        g_rules->GetString(1, *abilities->GetOrDefault(i), 0xb49ca166, &label);
        TiXmlElement *elem = new TiXmlElement(entryName);
        elem->SetAttribute("Index", i);
        elem->SetAttribute("ID", id);
        list->LinkEndChild(elem);
    }
}

static __forceinline void WriteHeroicStats(TiXmlElement *root, CreatureProperties *props, unsigned int tableId,
                                           const char *listName)
{
    TiXmlElement *heroicList = new TiXmlElement(listName);
    root->LinkEndChild(heroicList);
    C2DASource *heroicTable = g_rules->gdaStore->FindTable(tableId);
    if (heroicTable != 0)
    {
        ECBase::ECString name;
        int nameCol = heroicTable->FindColumn(0x1f872a59);
        int idCol = heroicTable->FindColumn(0x66fbc936);
        for (int r = 1; r < heroicTable->vf14(); ++r)
        {
            int id;
            heroicTable->GetStringByIndices(r, nameCol, &name);
            heroicTable->GetIntByIndices(r, idCol, &id);
            TiXmlElement *elem = new TiXmlElement(name.ToUtf8().c_str());
            elem->SetAttribute("ID", id);
            elem->SetAttribute("Current", (int)props->GetCurrent(id));
            elem->SetAttribute("Base", (int)props->GetBase(id));
            elem->SetAttribute("Total", (int)props->GetTotal(id));
            heroicList->LinkEndChild(elem);
        }
    }
}

static __forceinline void WriteHeroStats(ECBase::ECString &filePath)
{
    ECBase::ECString folderName;
    if (g_clientExoApp->GetParty() == 0)
    {
        return;
    }
    CCCreature *hero = GetHeroCreature(g_clientExoApp);
    SaveGame *save = g_clientExoApp->saveGame;
    if (hero == 0)
    {
        return;
    }
    if (save != 0)
    {
        folderName = save->characterFolderName;
        filePath = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"PLAYERS")).c_str() +
                   save->characterFolderName + "\\" + folderName + L".xml";
    }
    if (filePath.size() == 0)
    {
        return;
    }

    TiXmlDocument doc("HeroStats.xml");
    TiXmlDeclaration *decl = new TiXmlDeclaration("1.0", "UTF-8", "");
    TiXmlElement *root = new TiXmlElement("PlayerCharacter");
    doc.LinkEndChild(decl);
    doc.LinkEndChild(root);

    CAppearance *appearance = hero->appearance;
    CCCreatureStats *stats = hero->stats.Get();
    if (appearance == 0 || stats == 0)
    {
        return;
    }

    CCModule *mod = g_clientExoApp->GetModule();
    ECBase::ECString areaName;
    if (mod != 0)
    {
        CCArea *area = mod->CurrentArea();
        if (area != 0 && &area->areaName != 0)
        {
            areaName = *area->areaName.GetText();
        }
    }

    CreatureProperties *props = &stats->properties;
    int xpNeeded = 0;
    int xp = (int)GetPropTotal(props, 0x13);
    C2DASource *expTable = FindTableByNameRef(g_rules->gdaStore, L"exptable");
    if (expTable != 0)
    {
        int rows = expTable->vf14();
        for (int r = 0; r < rows; ++r)
        {
            expTable->GetIntByRowIndex(r, 0xa0f02e99, &xpNeeded);
            if (xpNeeded > xp)
            {
                break;
            }
        }
    }

    ECBase::ECString *heroName = hero->nameAttribute.GetValueAddress()->GetText();
    root->SetAttribute("Name", heroName->ToUtf8().c_str());
    root->SetAttribute("Folder", folderName.ToUtf8().c_str());
    root->SetAttribute("Portrait", (folderName + "_portrait.png").ToUtf8().c_str());
    root->SetAttribute("Avatar", (folderName + ".jpg").ToUtf8().c_str());
    int race = stats->GetRacialType();
    root->SetAttribute("Race", race);
    root->SetAttribute("Class", stats->GetClass());
    root->SetAttribute("Gender", (int)appearance->gender);
    root->SetAttribute("Area", areaName.ToUtf8().c_str());
    root->SetAttribute("Origin", stats->GetBackground());
    root->SetAttribute("SoundSet", hero->soundSetName.ToUtf8().c_str());
    SmartData::Attribute<Money *, SmartData::PointerMemberLookup> *moneyAttr = &hero->inventory.Get()->money;
    Money *money = moneyAttr->Get();
    root->SetAttribute("Money", money->total.Get());
    root->SetAttribute("CurrentHealth", (int)GetPropCurrent(props, 7));
    root->SetAttribute("MaxHealth", (int)GetPropTotal(props, 7));
    root->SetAttribute("CurrentStamina", (int)GetPropCurrent(props, 8));
    root->SetAttribute("MaxStamina", (int)GetPropTotal(props, 8));
    root->SetAttribute("Level", hero->GetLevel());
    root->SetAttribute("XP", xp);
    root->SetAttribute("XPNeeded", xpNeeded);
    root->SetAttribute("Platform", "PC");
    if (hero->portraitProperties.Get() != 0)
    {
        root->SetAttribute("Tint", (int)hero->portraitProperties.Get()->portraitTint.Get());
    }

    WriteAbilityList(root, stats, 2, "SpellList", "Spell");
    WriteAbilityList(root, stats, 1, "TalentList", "Talent");
    WriteAbilityList(root, stats, 3, "SkillList", "Skill");

    TiXmlElement *statList = new TiXmlElement("StatList");
    root->LinkEndChild(statList);
    unsigned int statIds[6] = {1, 2, 3, 4, 5, 6};
    for (unsigned int i = 0; i < 6; ++i)
    {
        ECBase::ECString statName;
        g_rules->gdaStore->FindTable(0x62)->GetStringByRowId(statIds[i], 0x1f872a59, &statName);
        TiXmlElement *elem = new TiXmlElement(statName.ToUtf8().c_str());
        elem->SetAttribute("Base", (int)props->GetBase(statIds[i]));
        elem->SetAttribute("Modifier", (int)props->GetModifier(statIds[i]));
        statList->LinkEndChild(elem);
    }

    WriteHeroicStats(root, props, 0x10d, "HeroicStatList");
    WriteHeroicStats(root, props, 0x10e, "HeroicPartyStatList");

    unsigned int activeSet = hero->equipment.Get()->GetActiveWeaponSet();
    ECBase::ECDynArray<unsigned int> storedIds(0);
    Equipment *eq = hero->equipment.Get();
    if (eq != 0)
    {
        eq->GetStoredItemIds(storedIds);
    }
    TiXmlElement *eqElem = new TiXmlElement("EquippedItems");
    eqElem->SetAttribute("ActiveSet", activeSet);
    root->LinkEndChild(eqElem);

    {
        ItemIteratorHandle it(hero->equipment.Get());
        while (it.IsValid() && it.handle != 0)
        {
            if (it.handle->Current() != 0)
            {
                unsigned int slot = it.GetLocation().slot;
                CCItem *item = it.handle != 0 ? it.handle->Current() : 0;
                ECBase::ECString itemName(*item->nameAttribute.GetValueAddress()->GetText());
                int stackSize = item->stackSize.Get();
                TiXmlElement *slotElem = new TiXmlElement("Slot");
                slotElem->SetAttribute("Index", slot);
                if (slot == 0 || slot == 1 || slot == 2)
                {
                    bool found = false;
                    for (unsigned int j = 0; j < storedIds.InlineSize(); ++j)
                    {
                        if (MatchesStoredId(j, item->CGameObject_data.Get(), storedIds.InlineSize(), storedIds))
                        {
                            found = true;
                            break;
                        }
                    }
                    if (found)
                    {
                        slotElem->SetAttribute("Set", activeSet == 0 ? 1 : 0);
                    }
                    else
                    {
                        slotElem->SetAttribute("Set", activeSet);
                    }
                }
                slotElem->SetAttribute("ResRef", item->tagText.ToUtf8().c_str());
                if (stackSize > 1)
                {
                    slotElem->SetAttribute("StackSize", stackSize);
                }
                eqElem->LinkEndChild(slotElem);

                ECBase::ECDynArray<int> propIds(0);
                item->CollectProperties(&propIds, 1);
                if (propIds.size() != 0)
                {
                    TiXmlElement *propList = new TiXmlElement("ItemPropertyList");
                    slotElem->LinkEndChild(propList);
                    TiXmlElement *powerList = new TiXmlElement("ItemPropertyPowerList");
                    slotElem->LinkEndChild(powerList);
                    for (unsigned int j = 0; j < propIds.size(); ++j)
                    {
                        TiXmlElement *propElem = new TiXmlElement("ItemProperty");
                        propElem->SetAttribute("Index", j);
                        propElem->SetAttribute("ID", *propIds.GetOrDefault(j));
                        TiXmlElement *powerElem = new TiXmlElement("ItemPropertyPower");
                        powerElem->SetAttribute("Index", j);
                        int power = 0;
                        item->SumPropertyPower(*propIds.GetOrDefault(j), &power, 1);
                        powerElem->SetAttribute("ID", power);
                        propList->LinkEndChild(propElem);
                        powerList->LinkEndChild(powerElem);
                    }
                }
            }
            if (it.handle != 0)
                it.handle->Next();
        }
    }

    doc.SaveFile(filePath.ToNarrow().c_str());
}

namespace Gff4
{
static __forceinline void InitializeField(Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

} // namespace Gff4
static __forceinline void InitializeField(Gff4::Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

namespace Gff4
{
static __forceinline int AddUniqueTemplate(ECBase::ECDynArray<Template> &templates, const Template &sorted)
{
    int idx = templates.IndexOf(sorted);
    if (idx == -1)
    {
        idx = templates.size();
        templates.push_back(sorted);
    }
    return idx;
}

} // namespace Gff4
template __declspec(noinline) std::vector<GUI::HeadPreset::Texture>::~vector();

template __declspec(noinline) std::vector<GUI::HeadPreset::MaterialVector>::~vector();

template __declspec(noinline) std::vector<GUI::HeadPreset::MaterialValue>::~vector();

template <> inline ECBase::ECDynArray<GUI::HeadPreset::Texture>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<GUI::HeadPreset::MaterialVector>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<GUI::HeadPreset::MaterialValue>::~ECDynArray()
{
}

using namespace GUI;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, RotatePaperdollLeftMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    RotatePaperdollLeftHandler;

template <> inline RotatePaperdollLeftHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, RotatePaperdollRightMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    RotatePaperdollRightHandler;

template <> inline RotatePaperdollRightHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, RotatePaperdollCameraMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    RotatePaperdollCameraHandler;

template <> inline RotatePaperdollCameraHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, SetCameraPresetMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    SetCameraPresetHandler;

template <> inline SetCameraPresetHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_SetCameraPresetMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, CharGenAssignAttributeMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    CharGenAssignAttributeHandler;

template <> inline CharGenAssignAttributeHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage);
}

namespace
{
template <class T> T ReadValueAt(void *data, unsigned int offset);

template <> __forceinline int ReadValueAt<int>(void *data, unsigned int offset)
{
    return static_cast<int>(Gff4::ReadDwordAt(data, offset));
}

template <> __forceinline float ReadValueAt<float>(void *data, unsigned int offset)
{
    return Gff4::ReadFloat(data, offset);
}

} // namespace
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, EquipmentChangedMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    EquipmentChangedHandler;

template <> inline EquipmentChangedHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_EquipmentChangedMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, CharGenAssignAbilityMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    CharGenAssignAbilityHandler;

template <> inline CharGenAssignAbilityHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, LoadSeededCharactersMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    LoadSeededCharactersHandler;

template <> inline LoadSeededCharactersHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_LoadSeededCharactersMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, UpdatePaperDollFromSeededCharacterMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    UpdatePaperDollFromSeededCharacterHandler;

template <> inline UpdatePaperDollFromSeededCharacterHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage);
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPaperdoll, UpdatePortraitMessage,
                                                        &GUI::GUIPaperdoll::HandleMessage>
    UpdatePortraitHandler;

template <> inline UpdatePortraitHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GUI::GUIPaperdoll::HandleMessage_UpdatePortraitMessage);
}

// FUNCTION: 0x007B1650 GUI::GUIPaperdoll::Command::~Command
void ForceCommandDestructor(GUI::GUIPaperdoll::Command *c)
{
    c->GUI::GUIPaperdoll::Command::~Command();
}

// FUNCTION: 0x007B1680
void GUI::GUIPaperdoll::CommandCreateCreature::Finish()
{
    if (busy)
    {
        AnimBase *a = pendingCreature->GetAnimation();
        if (a->HasAnyLodSlot())
        {
            do
            {
                Sleep(10);
                g_lodManager.Update(0.0f);
                a = pendingCreature->GetAnimation();
            } while (a->HasAnyLodSlot());
        }
        Execute();
        busy = false;
    }
}

// FUNCTION: 0x007B16F0
void GUI::GUIPaperdoll::CommandCreateMorph::Finish()
{
    if (busy != 0)
    {
        owner->done.Wait(0xffffffff);
        Execute();
        busy = 0;
    }
}

// FUNCTION: 0x007B1720
void GUI::GUIPaperdoll::RefreshTokens()
{
    tokenObserver.Refresh();
}

// FUNCTION: 0x007B1730
GraphicsStructures::GraphicsStructuresManager *GetGraphicsStructures()
{
    return GraphicsStructures::GetManager();
}

// FUNCTION: 0x007B1740
void CharGen::PreloadRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        ECResMan::Manager()->LoadRim(RimNameArgument(s_rimNames[i]), false, 0, 0, -1, -1, -1);
    }
}

// FUNCTION: 0x007B17E0
void CharGen::WaitForRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        int state;
        do
        {
            state = ECResMan::Manager()->GetRimLoadState(RimNameArgument(s_rimNames[i]));
        } while (state == 1);
    }
}

// FUNCTION: 0x007B1880
void CharGen::ReleaseRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        ECResMan::Manager()->ReleaseRim(static_cast<const ECBase::ECString &>(s_rimNames[i]));
    }
}

// FUNCTION: 0x007B1910
void *Gff4::FlatRef::GetFieldRefById(FieldRef *out, unsigned int key)
{
    Gff4::TemplateView buf;
    void *field = ((TemplateView *)GetTemplateView(&buf))->FindFieldById(key);
    GetFieldRef(out, field);
    return out;
}

// FUNCTION: 0x007B1970
void *SetCameraPresetMessage::Create()
{
    return new SetCameraPresetMessage();
}

// FUNCTION: 0x007B19F0 GUI::HeadPreset::MaterialValue::MaterialValue
// FUNCTION: 0x007B1A60 GUI::HeadPreset::MaterialVector::MaterialVector
// FUNCTION: 0x007B1AE0 GUI::HeadPreset::Texture::Texture

// FUNCTION: 0x007B1CA0 SmartData::operator==<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>

// FUNCTION: 0x007B1E10
void *EquipmentChangedMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x007B1E40
void *EquipmentChangedMessage::Clone()
{
    return new EquipmentChangedMessage(*this);
}

// FUNCTION: 0x007B1EB0
void EquipmentChangedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x007B1ED0
void *EquipmentChangedMessage::GetName()
{
    static ECBase::ECString s_name(L"EquipmentChangedMessage");
    return &s_name;
}

// FUNCTION: 0x007B1F40
void *SetCameraPresetMessage::GetType()
{
    if ((SetCameraPresetMessage::GetType::s_guard & 1) == 0)
    {
        SetCameraPresetMessage::GetType::s_guard = SetCameraPresetMessage::GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x007B1F70
void *SetCameraPresetMessage::Clone()
{
    return new SetCameraPresetMessage(*this);
}

typedef struct SetCameraPresetMessage::GetType GetTypeGuard;
// FUNCTION: 0x007B1FE0
void SetCameraPresetMessage::InitType()
{
    if ((GetTypeGuard::s_guard & 1) == 0)
    {
        GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x007B2000
void *SetCameraPresetMessage::GetName()
{
    static ECBase::ECString s_name(L"SetCameraPresetMessage");
    return &s_name;
}

// Read: the exe folds this body with Messages::Message::Read_* (0x00775B90)
void SetCameraPresetMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadInt32(&cameraPreset);
}

// From
// src/GUI/0x007B2070_GUI_GUIPaperdoll_CommandCreateCreature_CommandCreateCreature.cpp
// FUNCTION: 0x007B2070
CommandCreateCreature::CommandCreateCreature(int req, void *src, void *pd, bool a, bool b)
    : request(req), pendingCreature(0), source((CCCreature *)src), paperdoll((GUIPaperdoll *)pd), flagA(a), flagB(b)
{
    appearance.CopyFrom(((CCCreature *)src)->appearance);
}

// From
// src/GUI/0x007B2120_GUI_GUIPaperdoll_CommandCreateCreature_CommandCreateCreature.cpp
// FUNCTION: 0x007B2120
GUI::GUIPaperdoll::CommandCreateCreature::~CommandCreateCreature()
{
    if (pendingCreature)
    {
        delete pendingCreature;
    }
}

// FUNCTION: 0x007B21B0
void GUI::GUIPaperdoll::UnregisterToken()
{
    ClearToken(L"Paperdoll");
}

// FUNCTION: 0x007B2230
void GUI::GUIPaperdoll::RemovePaperCreature()
{
    if (paperCreature.Get())
    {
        CCCreature *o = paperCreature.Get();
        if (o->HasAnimationModel() && p84 != 0)
        {
            paperCreature.Get()->ResetVisualState();
            if (flag6C != 0)
            {
                CCCreature *p = paperCreature.Get();
                if (p)
                {
                    delete p;
                }
            }
        }
        paperCreature.Set(0);
    }
}

// FUNCTION: 0x007B22A0
void GUI::GUIPaperdoll::SetOrientation(float *quaternion)
{
    float *dst = &creatureOrientation.x;
    dst[0] = quaternion[0];
    dst[1] = quaternion[1];
    dst[2] = quaternion[2];
    dst[3] = quaternion[3];
    if (paperCreature.Get() != 0)
    {
        CCObject *obj = paperCreature.Get();
        void *model = obj->CCObject::GetCurrentModel();
        char *o = model ? (char *)model - 8 : 0;
        ((Graphics::IBaseObject *)(o + 8))->SetOrientation(&creatureOrientation);
    }
}

// FUNCTION: 0x007B2310
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollLeftMessage(void *msg)
{
    float scale = (float)g_graphics->sceneTime;
    float angle = (float)(scale * rotationSpeed * 0.0010000000474974513);
    Quaternion local10;
    Quaternion *quaternion = &creatureOrientation;
    Quaternion *r = Quaternion::Multiply(&local10, *quaternion, Quaternion::FromYawPitchRoll(angle, 0.0f, 0.0f));
    quaternion->x = r->x;
    quaternion->y = r->y;
    quaternion->z = r->z;
    quaternion->w = r->w;
    SetOrientation(&quaternion->x);
    return true;
}

// FUNCTION: 0x007B23A0
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollRightMessage(void *msg)
{
    float a = (float)g_graphics->sceneTime;
    Quaternion *quat = &creatureOrientation;
    float yaw = (float)(-a * rotationSpeed * 0.0010000000474974513);
    Quaternion product;
    Quaternion *p = Quaternion::Multiply(&product, *quat, Quaternion::FromYawPitchRoll(yaw, 0.0f, 0.0f));
    quat->x = p->x;
    quat->y = p->y;
    quat->z = p->z;
    quat->w = p->w;
    SetOrientation(&quat->x);
    return true;
}

// FUNCTION: 0x007B2430
bool GUI::GUIPaperdoll::HandleMessage_RotatePaperdollCameraMessage(void *msg)
{
    float *m = (float *)msg;
    if (cameraBlendActive != 0)
    {
        cameraBlendActive = 0;
        cameraBlendElapsed = (float)((double)s_cameraBlendExtraSeconds + 4.0);
        g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraTargetPosition, 0.0f, 0);
        g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraTargetOrientation, 0.0f, false);
    }
    __declspec(align(16)) Quaternion tail2;
    __declspec(align(16)) Quaternion local50;
    Quaternion *r =
        Quaternion::Multiply(&local50, creatureOrientation, Quaternion::FromYawPitchRoll(-m[1], 0.0f, 0.0f));
    CopyQuat(&creatureOrientation, r);
    SetOrientation(&creatureOrientation.x);
    if (attr144.Get() == 1)
    {
        float local54 = m[2];
        if (-60.0 > local54 + cameraPitch)
        {
            local54 = (float)(-60.0 - cameraPitch);
        }
        else if (10.0 < local54 + cameraPitch)
        {
            local54 = (float)(10.0 - cameraPitch);
        }
        cameraPitch = local54 + cameraPitch;
        local54 = (float)(local54 * 0.017453279346227646);
        __declspec(align(16)) Quaternion local40;
        {
            __declspec(align(16)) Quaternion tmp1;
            local40.FromAxisAngle(
                &Vector3::Normalized((Vector3 *)&tmp1, cameraOrientation.GetXAxis((Vector3 *)&local50))->x, local54);
        }
        _mm_store_ps(&cameraPosition.x, _mm_sub_ps(_mm_load_ps(&cameraPosition.x), _mm_load_ps(&cameraPivot.x)));
        {
            __declspec(align(16)) Quaternion tmp2;
            Vector3 *rv = Quaternion::RotateVector((Vector3 *)&tmp2, &local40, (const Vector3 *)&cameraPosition);
            _mm_store_ps(&cameraPosition.x, _mm_load_ps(&rv->x));
        }
        _mm_store_ps(&cameraPosition.x, _mm_add_ps(_mm_load_ps(&cameraPivot.x), _mm_load_ps(&cameraPosition.x)));
        {
            __declspec(align(16)) Quaternion tmp3;
            Quaternion *mq = Quaternion::Multiply(&tmp3, local40, cameraOrientation);
            CopyQuat(&cameraOrientation, mq);
        }
        if (paperdollMode == 1)
        {
            g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraPosition, 0.0f, 0);
            g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraOrientation, 0.0f, false);
            return true;
        }
        if (sceneCamera != 0)
        {
            CopyQuat(&local50, &cameraOrientation);
            Quaternion *p = Quaternion::Multiply(&tail2, local50, Quaternion::FromYawPitchRoll(0.0f, 90.0f, 0.0f));
            CopyQuat(&local50, p);
            Quaternion *c = local50.Conjugate(&tail2);
            CopyQuat(&local50, c);
            sceneCamera->SetPositionOrientation(&cameraPosition.x, &local50.x);
        }
    }
    return true;
}

// From src/GUI/0x007B2730_PortraitSettings_CopyFrom.cpp
// FUNCTION: 0x007B2730
void PortraitSettings::CopyFrom(void *source)
{
    PortraitSettings *src = (PortraitSettings *)source;
    lookUpDown = src->lookUpDown;
    turnLeftRight = src->turnLeftRight;
    cameraDistance = src->cameraDistance;
    moveLeftRight = src->moveLeftRight;
    moveUpDown = src->moveUpDown;
    portraitTint.Set(src->portraitTint.Get());
    expressionTime = src->expressionTime;
}

// FUNCTION: 0x007B2780 ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::At

// FUNCTION: 0x007B27C0 SmartData::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute<unsigned char,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>

// From src/GUI/0x00A27970_SoftwareResample.cpp
// Candidate for 0x00A27970 SoftwareResample.

void __stdcall ResampleImage(unsigned char *dst, int dstWidth, int dstHeight, int dstPitch, const unsigned char *src,
                             int srcWidth, int srcHeight, int srcPitch, int mode);

static __forceinline const ECBase::ECString &FindFileAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

// FUNCTION: 0x007B27F0 ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::At

// FUNCTION: 0x007B2830 ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>::At

// FUNCTION: 0x007B2930 std::_Find<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x007B2A30
GUI::GUIPaperdoll::CommandCreateMorph::~CommandCreateMorph()
{
    if (owner != 0 && worker != 0)
    {
        if (worker->status != 3)
        {
            owner->done.Wait(0xffffffff);
        }
        if (owner != 0)
        {
            delete owner;
        }
        ECResMan::ReadRequest *w = worker;
        if (w != 0)
        {
            w->mutex.~Mutex();
            ::operator delete(w);
        }
    }
}

static __forceinline Math::Vector4f &CopyCameraVector(Math::Vector4f &to, const Math::Vector4f &from)
{
    to.v = from.v;
    return to;
}

static __forceinline bool HasCreatureTag(ECBase::ECString &tag, const wchar_t *name)
{
    return tag == name;
}

static __forceinline float BoundsExtent(const Math::Vector4f &from, const Math::Vector4f &to,
                                        Math::Vector4f &difference, Vector3 &xyz)
{
    return Vector3::Magnitude(
        *static_cast<Vector3 *>(xyz.FromHomogeneous(Math::Vector4f::SubHomogeneous(&difference, &from, &to))));
}

static __forceinline void ScaleCameraAxis(Math::Vector4f *__restrict out, const Vector3 *__restrict axis,
                                          const float scale)
{
    out->x = scale * axis->x;
    out->y = scale * axis->y;
    out->z = scale * axis->z;
}

// inline, not forced: the original stores the height to the stack and reloads it
// before the multiply, and the SubHomogeneous argument registers follow from that
static inline float AppearanceHeight(const CAppearance *appearance)
{
    return appearance->height;
}

static __forceinline void *__cdecl operator new(size_t, Quaternion *p) throw()
{
    return p;
}

static __forceinline void *__cdecl operator new(size_t, Vector3 *p) throw()
{
    return p;
}

// FUNCTION: 0x007B2AF0
void GUI::GUIPaperdoll::UpdateCharacterPortrait()
{
    SaveGame *saveGame = g_clientExoApp->saveGame;
    if (saveGame != 0)
    {
        saveGame->CreateCharacterFolder();
    }
    if (paperCreature.Get() != 0)
    {
        if (paperCreature.Get()->portraitRenderer != 0)
        {
            PortraitRenderer *p = paperCreature.Get()->portraitRenderer;
            p->SavePortraitImage(0);
            paperCreature.Get()->portraitRenderer->UpdateGraphicsObject();
        }
        ECBase::ECString hero("hero");
        CClientExoApp *app = g_clientExoApp;
        if (app != 0 && app->GetParty() != 0 && app->saveGame != 0)
        {
            if (saveGame != 0)
            {
                hero = saveGame->characterFolderName;
            }
            ECBase::ECString out;
            {
                ECBase::ECString::Format(&out, L"%ls%ls\\%ls.jpg", FindAliasCStr(L"PLAYERS"), FolderCStr(app),
                                         hero.c_str());
            }
            if (paperdollMode == 1)
            {
                g_graphics->GetRenderer();
            }
            if (screenshotPaperdoll != 0)
            {
                ((Renderer::Renderer *)screenshotPaperdoll->p84->offscreenTarget)
                    ->QueueScreenshot(
                        Renderer::ShaderParameter(out, 4, 0, Renderer::ShaderParameter::Vec4I(), 0, 1, -1));
                ((Renderer::Renderer *)screenshotPaperdoll->p84->offscreenTarget)->SaveQueuedScreenshots();
            }
        }
    }
}

// FUNCTION: 0x007B2D80
void GUI::GUIPaperdoll::SetModelParts3And4Flag(bool flag)
{
    CCCreature *o = *paperCreature.GetValueAddress();
    AnimBaseWield *w = (AnimBaseWield *)o->GetAnimation();
    if (w != 0 && (w->flags & 2) != 0)
    {
        for (int i = 3; i < 5; ++i)
        {
            Graphics::IBaseObject *x = w->GetWeapon(i);
            if (x != 0)
            {
                if (flag)
                    x->SetFlagBits(1);
                else
                    x->ClearFlagBits(1);
            }
        }
    }
}

namespace Online
{
// FUNCTION: 0x007B2DF0
void UploadCharacterInfo(bool silent)
{
    SaveGame *saveGame;
    if ((!silent || g_ClientOptions == 0 || g_ClientOptions->autoUploadProfile.Get() != 0) &&
        (saveGame = g_clientExoApp->saveGame) != 0)
    {
        ECBase::ECString folder(saveGame->characterFolderName);
        LockerUploadRequest req1;
        req1.fileName = folder + L".xml";
        req1.description.Assign(L"");
        req1.resourceType = 0x835;
        req1.category = 2;
        req1.directory = FindFileAlias(L"PLAYERS").c_str() + folder;
        req1.silent = silent;
        bool queued = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req1) >= 0;
        if (queued == true)
        {
            {
                LockerUploadRequest req2;
                req2.fileName = folder;
                req2.description.Assign(L"Character image");
                req2.resourceType = 0xce9;
                req2.category = 3;
                req2.directory = FindFileAlias(L"PLAYERS").c_str() + folder;
                req2.silent = silent;
                queued = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req2) >= 0;
            }
            if (queued == true)
            {
                LockerUploadRequest req3;
                req3.fileName = folder + L"_portrait";
                req3.description.Assign(L"Character portrait");
                req3.resourceType = 0xce7;
                req3.category = 4;
                req3.directory = FindFileAlias(L"PLAYERS").c_str() + folder;
                req3.silent = silent;
                queued = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req3) >= 0;
            }
        }
        if (!silent && !queued)
        {
            PopupData popup;
            popup.first.SetStringId(0x5cf9d);
            popup.showInputBox = queued;
            popup.locs28[0].SetStringId(0x4f76b);
            popup.slots[0].Assign(L"GUI.DialogBoxClosed");
            GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
            if (gui != 0)
            {
                gui->ShowPopup(&popup);
            }
        }
    }
}

} // namespace Online
// FUNCTION: 0x007B3310
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollLeftMessage()
{
    RotatePaperdollLeftHandler *h = new RotatePaperdollLeftHandler;
    if ((RotatePaperdollLeftMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollLeftMessage::GetType::s_guard |= 1;
        RotatePaperdollLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &RotatePaperdollLeftMessage::s_classInfo, h);
}

// FUNCTION: 0x007B3390
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollRightMessage()
{
    RotatePaperdollRightHandler *h = new RotatePaperdollRightHandler;
    if ((RotatePaperdollRightMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollRightMessage::GetType::s_guard |= 1;
        RotatePaperdollRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &RotatePaperdollRightMessage::s_classInfo, h);
}

// FUNCTION: 0x007B3410
void GUI::GUIPaperdoll::RegisterHandler_RotatePaperdollCameraMessage()
{
    RotatePaperdollCameraHandler *h = new RotatePaperdollCameraHandler;
    if ((RotatePaperdollCameraMessage::GetType::s_guard & 1) == 0)
    {
        RotatePaperdollCameraMessage::GetType::s_guard |= 1;
        RotatePaperdollCameraMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &RotatePaperdollCameraMessage::s_classInfo, h);
}

// The head-morph map's members, emitted for g_paperdollHeadMorphByCreature.
// FUNCTION: 0x007B38A0
void GUI::GUIPaperdoll::UpdateCamera(int preset)
{
    static float s_pitchDegrees = -10.0f, s_fovChargen = 45.0f, s_fovOutsideChargen = 40.0f, s_headSideOffset = -0.19f,
                 s_headHeightOffset = -0.05f, s_headDistance = 0.65f, s_yawDegrees = 180.0f, s_bodyShiftScale = -0.7f,
                 s_fitMargin = 1.1f, s_cameraHeightOffset = 0.0f;
    static float *const s_cameraHeightOffsetPtr = &s_cameraHeightOffset;
    static const float s_cameraFarDistance = 200.0f, s_charGenSubjectHeight = 1.9f, s_shaleSubjectHeight = 2.1f;

    struct __declspec(align(16)) CameraWorkspace
    {
        Math::Vector4f origin;
        Math::Vector4f ignored;
        Math::Vector4f bottom;
        __declspec(align(16)) Vector3 bodyDir, headDir, bodyAxis;
        Math::Vector4f bodyRotated;
        __declspec(align(16)) Vector3 depthDirection, widthDirection, headAxis;
        __declspec(align(16)) Quaternion bodyRotation;
        Math::Vector4f widthDifference;
        Quaternion conjugate;
        __declspec(align(16)) Quaternion headRotation;
        Math::Vector4f depthDifference;
        Math::Vector4f headRotated;

        // the corner output no longer needed holds the half subject height
        __forceinline double &HalfHeight()
        {
            return *reinterpret_cast<double *>(&ignored);
        }
    } work;

    struct ViewScalars
    {
        float offset, fov;
    } view;
    attr144.Set(preset);
    cameraPitch = s_pitchDegrees;
    view.fov = g_clientExoApp->gameModeController->GetGameMode() == 11 ? s_fovChargen : s_fovOutsideChargen;
    if (preset)
    {
        if (!paperCreature.Get())
            return;
        view.offset = s_headSideOffset;
        if (paperdollMode != 1)
            view.offset = 0;
        cameraTargetOrientation =
            *::new (&work.headRotation) Quaternion(Quaternion::FromYawPitchRoll(s_yawDegrees, cameraPitch, 0));
        work.origin.x = 0;
        work.origin.y = 0;
        work.origin.z = 0;
        work.origin.w = 1;
        paperCreature.Get()->HeadTransform(&work.origin.x);
        cameraPivot.NormalizedW(&work.origin.x);
        CopyCameraVector(cameraTargetPosition, creaturePosition);
        cameraTargetPosition.z = cameraPivot.z + s_headHeightOffset;
        work.headDir.x = 0;
        work.headDir.y = s_headDistance;
        work.headDir.z = 0;
        {
            Math::Vector4f *rotated =
                Quaternion::RotateVector(&work.headRotated, &cameraTargetOrientation, &work.headDir);
            _mm_store_ps(&cameraTargetPosition.x,
                         _mm_sub_ps(_mm_load_ps(&cameraTargetPosition.x), _mm_load_ps(&rotated->x)));
        }
        Vector3 *axis = QuaternionGetXAxis(cameraTargetOrientation, &work.headAxis);
        {
            Math::Vector4f side;
            ScaleCameraAxis(&side, axis, view.offset);
            cameraTargetPosition.v = _mm_sub_ps(_mm_load_ps(&cameraTargetPosition.x), side.v);
        }
        SetModelParts3And4Flag(false);
    }
    else
    {
        float depth, height;
        struct
        {
            float unused, width;
        } extent;
        GameModeController *controller = g_clientExoApp->gameModeController;
        depth = 0;
        extent.width = 0;
        view.offset = 0;
        if (controller->GetGameMode() == 11)
            height = s_charGenSubjectHeight;
        else if (sourceCreature && HasCreatureTag(sourceCreature->tagText, L"gen00fl_shale"))
        {
            height = s_shaleSubjectHeight;
            view.offset = -0.1f;
        }
        else if (sourceCreature && sourceCreature->appearance && sourceCreature->appearance->GetAppearanceType() == 14)
            height = 3.8f;
        else
        {
            if (!paperCreature.Get() || !paperCreature.Get()->GetAnimation() ||
                !paperCreature.Get()->GetAnimation()->modelLods->currentModel)
                return;
            Math::Vector4f right;
            work.origin.x = 0;
            work.origin.y = 0;
            work.origin.z = 0;
            work.origin.w = 1;
            work.bottom.w = 1;
            right.w = 1;
            work.ignored.w = 1;
            work.bottom.x = 0;
            work.bottom.y = 0;
            work.bottom.z = 0;
            right.x = 0;
            right.y = 0;
            right.z = 0;
            work.ignored.x = 0;
            work.ignored.y = 0;
            work.ignored.z = 0;
            paperCreature.Get()->GetAnimation()->modelLods->currentModel->GetWorldBoundingBoxCorners(
                &work.origin, &work.bottom, &right, &work.ignored, &work.ignored, &work.ignored, &work.ignored,
                &work.ignored);
            height = (float)(AppearanceHeight(paperCreature.Get()->appearance) * 1.100000023841858);
            depth = BoundsExtent(work.origin, work.bottom, work.depthDifference, work.depthDirection);
            extent.width = BoundsExtent(work.origin, right, work.widthDifference, work.widthDirection);
        }
        work.HalfHeight() = height * 0.5;
        height = (float)(view.fov * 0.017453279346227646 * 0.5);
        height = (float)tan(height);
        height = (float)(work.HalfHeight() / height);
        height = height * s_fitMargin;
        height = (float)(height + depth * 0.5);
        if (paperdollMode == 0 && paperCreature.Get() && paperCreature.Get()->appearance)
        {
            ECBase::ECString race;
            g_rules->GetString(2, paperCreature.Get()->appearance->GetAppearanceType(), 0x364f5082, &race);
            if (race == L"C")
            {
                Graphics::RenderTarget *__restrict viewport = p80->GetRenderTarget();
                if (viewport)
                {
                    double metric;
                    metric = viewport->GetWidth();
                    depth = (float)(metric / viewport->GetHeight());
                    metric = extent.width * 0.5;
                    depth = (float)(depth * view.fov * 0.017453279346227646 * 0.5);
                    depth = (float)tan(depth);
                    depth = (float)(metric / depth);
                    depth = (float)(depth + extent.width * 0.4000000059604645);
                    if (depth > height)
                        height = depth;
                }
            }
        }
        float shift = s_bodyShiftScale;
        if (paperdollMode != 1)
            shift = 0;
        cameraTargetOrientation =
            *::new (&work.bodyRotation) Quaternion(Quaternion::FromYawPitchRoll(s_yawDegrees, cameraPitch, 0));
        CopyCameraVector(cameraTargetPosition, creaturePosition);
        cameraTargetPosition.z =
            (float)(*s_cameraHeightOffsetPtr + work.HalfHeight() + view.offset + cameraTargetPosition.z);
        work.bodyDir.x = 0;
        work.bodyDir.y = height;
        work.bodyDir.z = 0;
        {
            Math::Vector4f *rotated =
                Quaternion::RotateVector(&work.bodyRotated, &cameraTargetOrientation, &work.bodyDir);
            cameraTargetPosition.v = _mm_sub_ps(_mm_load_ps(&cameraTargetPosition.x), rotated->v);
        }
        Vector3 *axis = QuaternionGetXAxis(cameraTargetOrientation, &work.bodyAxis);
        {
            Math::Vector4f side;
            ScaleCameraAxis(&side, axis, shift);
            cameraTargetPosition.v = _mm_sub_ps(_mm_load_ps(&cameraTargetPosition.x), side.v);
        }
        CopyCameraVector(cameraPivot, creaturePosition);
        cameraPivot.z = (float)(view.offset + work.HalfHeight() + cameraPivot.z);
    }
    if (paperdollMode == 1)
    {
        g_clientExoApp->gameModeController->cameraRig->SetFOV(view.fov, 0, 0);
        if (snapNextCameraPreset == 1)
        {
            CopyCameraVector(cameraPosition, cameraTargetPosition);
            cameraOrientation = cameraTargetOrientation;
            cameraBlendActive = 0;
            snapNextCameraPreset = 0;
            g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraPosition, 0, 0);
            g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraOrientation, 0, false);
        }
        else
        {
            cameraBlendActive = 1;
            cameraBlendElapsed = 0;
        }
    }
    else
    {
        CopyCameraVector(cameraPosition, cameraTargetPosition);
        cameraOrientation = cameraTargetOrientation;
        Quaternion orientation = cameraOrientation;
        orientation = *Quaternion::Multiply((Quaternion *)&work.bodyRotated, orientation,
                                            *::new (&work.bodyAxis) Quaternion(Quaternion::FromYawPitchRoll(0, 90, 0)));
        orientation = *orientation.Conjugate(&work.conjugate);
        if (sceneCamera)
        {
            sceneCamera->SetPositionOrientation(&cameraPosition.x, &orientation.x);
            float radians = (float)(view.fov * 0.017453279346227646);
            sceneCamera->SetFieldOfView(radians);
            sceneCamera->SetNearFar(0.1f, s_cameraFarDistance);
            Graphics::RenderTarget *viewport = p80->GetRenderTarget();
            if (viewport)
                sceneCamera->SetViewport(0, 0, viewport->GetWidth(), viewport->GetHeight());
        }
    }
}

// FUNCTION: 0x007B4210
void GUI::GUIPaperdoll::LoadHeadFromCharFile(void *fileName)
{
    if (paperCreature.Get())
    {
        if (paperCreature.Get() && paperCreature.Get())
        {
            CCObject *o = paperCreature.Get();
            Graphics::IBaseObject *model = (Graphics::IBaseObject *)o->CCObject::GetCurrentModel();
            model->ClearMorph();
        }
        ResetMorphEditor();
        Resources res = Resources::Find(*(ECBase::ECString *)fileName, DAT_00AF046C);
        if (!res.resource)
            return;
        {
            unsigned sz = res.Size();
            Gff4::ImageView iv;
            iv.data = res.Data();
            iv.size = sz;
            if (iv.data && sz > 0x1c && *(int *)iv.data == 0x20464647 && ((int *)iv.data)[1] == 0x302e3456)
            {
                Gff4::StructReader root;
                iv.GetRootStructReader(&root);
                Gff4::StructReader head = root.ReadStructById(Gff4::FieldId::CharMOP);
                LoadHeadPresetFile(&head, false);
                ECBase::ECString text = root.ReadWStringById(Gff4::FieldId::CharHeadName, ECBase::ECString());
                int idx = GetHeroRaceGenderIndex();
                void *cfg = CharGenMorphConfig::Get();
                ECBase::ECDynArray<ECBase::ECString> *vec =
                    (ECBase::ECDynArray<ECBase::ECString> *)((char *)cfg + (idx + 1) * 16);
                for (unsigned i = 0; i < vec->size(); ++i)
                {
                    if ((*vec)[i] == text)
                    {
                        headPreset = (float)i;
                        break;
                    }
                }
                ReadSlidersFromRecipe();
                KeepNonSliderTargets();
                BuildAndApplyHeadMorph(0);
                if (lister2d0)
                    lister2d0->_purecall();
            }
        }
    }
}

// FUNCTION: 0x007B49B0
bool GUI::GUIPaperdoll::HandleMessage_SetCameraPresetMessage(const ::SetCameraPresetMessage *msg)
{
    UpdateCamera(msg->cameraPreset);
    return true;
}

// FUNCTION: 0x007B49D0 Map<unsigned int,Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::GetOrDefault

// FUNCTION: 0x007B4A60 ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::IndexOf

// FUNCTION: 0x007B4AF0
void GUI::GUIPaperdoll::RegisterHandler_SetCameraPresetMessage()
{
    SetCameraPresetHandler *h = new SetCameraPresetHandler;
    if ((SetCameraPresetMessage::GetType::s_guard & 1) == 0)
    {
        SetCameraPresetMessage::GetType::s_guard |= 1;
        SetCameraPresetMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &SetCameraPresetMessage::s_classInfo, h);
}

inline Resources::~Resources()
{
    Release();
}

static __forceinline Gff4::Field *FindField(Gff4::FlatRef &ref, unsigned id)
{
    return ref.GetTemplateView().FindFieldById(id);
}

namespace
{
__forceinline Gff4::Field *FindField(Gff4::StructReader &reader, unsigned int id)
{
    Gff4::TemplateView view;
    return reader.GetTemplateView(&view)->FindFieldById(id);
}

__forceinline unsigned int ReadDwordById(Gff4::StructReader &reader, unsigned int id, const unsigned int &fallback)
{
    Gff4::Field *field = FindField(reader, id);
    return reader.ReadDword(field, const_cast<unsigned int *>(&fallback));
}

__forceinline unsigned char ReadByteById(Gff4::StructReader &reader, unsigned int id, const unsigned char &fallback)
{
    Gff4::Field *field = FindField(reader, id);
    return reader.ReadByte(field, const_cast<unsigned char *>(&fallback));
}

__forceinline Gff4::ListReader ReadListById(Gff4::StructReader &reader, unsigned id)
{
    Gff4::Field *field = FindField(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset = *reinterpret_cast<const int *>(reader.dataPtr + fieldOffset);
        if (offset != -1)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            Gff4::ImageHeader *image = reader.image;
            unsigned size = reader.imageSize;
            unsigned base = reinterpret_cast<unsigned>(image);
            unsigned address = base + image->dataBase + offset;
            return Gff4::ListReader(address, base, size, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

// Adds each value of a list of scalars to the attribute's array, once.
static __forceinline void ReadUniqueInts(
    Gff4::StructReader &reader, unsigned int id,
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup> &attr)
{
    Gff4::StructReader::ListPointer list;
    reader.MakeListReader(&list, FindField(reader, id));
    if (reader.dataPtr != 0)
    {
        const char *data = list.data;
        unsigned int offset = list.offset;
        unsigned int count = data && offset != ~0u ? *reinterpret_cast<const unsigned int *>(data + offset) : 0;
        ECBase::ECDynArray<SmartData::Attribute<int> > *values = attr.GetValueAddress();
        for (unsigned i = 0; i < count; ++i)
        {
            SmartData::Attribute<int> value(ReadValueAt<int>(list.data, offset + (i + 1) * sizeof(int)));
            if (values->IndexOf(value) != -1)
                continue;
            values->push_back(value);
        }
        attr.NotifyObservers();
    }
}

static __forceinline void ReadUniqueFloats(
    Gff4::StructReader &reader, unsigned int id,
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float> >, SmartData::IndexedMemberLookup> &attr)
{
    Gff4::StructReader::ListPointer list;
    reader.MakeListReader(&list, FindField(reader, id));
    if (reader.dataPtr != 0)
    {
        const char *data = list.data;
        unsigned int offset = list.offset;
        unsigned int count = data && offset != ~0u ? *reinterpret_cast<const unsigned int *>(data + offset) : 0;
        ECBase::ECDynArray<SmartData::Attribute<float> > *values = attr.GetValueAddress();
        for (unsigned i = 0; i < count; ++i)
        {
            SmartData::Attribute<float> value(ReadValueAt<float>(list.data, offset + (i + 1) * sizeof(float)));
            if (values->IndexOf(value) != -1)
                continue;
            values->push_back(value);
        }
        attr.NotifyObservers();
    }
}

} // namespace
// FUNCTION: 0x007B4BB0
void GUI::GUIPaperdoll::Update(float dt)
{
    if (attr144.Get() != 1)
    {
        idleAnimationTimer = idleAnimationTimer - dt;
    }
    if (idleAnimationTimer <= 0.0f)
    {
        int r = RandMod(5) + 0x280;
        if (paperCreature.Get() != 0)
        {
            paperCreature.Get()->Play(r, 1.0f, -2.0f, 1);
        }
        unsigned int u = RandModU(0x28);
        idleAnimationTimer = (float)((float)u + 10.0 + idleAnimationTimer);
    }
    if (paperCreature.Get() != 0)
    {
        paperCreature.Get()->DispatchAnimationEvents(false);
    }
    if (paperdollMode == 1)
    {
        if (cameraBlendActive != 0)
        {
            Math::Vector4f *pCur = &cameraPosition;
            Math::Vector4f *pTgt = &cameraTargetPosition;
            float d = Math::Vector4f::DistanceSquared(pTgt, pCur);
            if (!(d < 1e-6f))
            {
                float v = cameraBlendElapsed + dt;
                cameraBlendElapsed = v;
                float lim = (float)(s_cameraBlendExtraSeconds + 4.0);
                if (v > lim)
                {
                    _mm_store_ps(&pCur->x, _mm_load_ps(&pTgt->x));
                    Quaternion *o1 = &cameraOrientation;
                    o1->x = cameraTargetOrientation.x;
                    o1->y = cameraTargetOrientation.y;
                    o1->z = cameraTargetOrientation.z;
                    o1->w = cameraTargetOrientation.w;
                    cameraBlendActive = 0;
                    cameraBlendElapsed = 0.0f;
                    g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraPosition, 0.0f, 0);
                    g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraOrientation, 0.0f, false);
                }
                else
                {
                    v = (float)(v / (s_cameraBlendExtraSeconds + 4.0));
                    Math::Vector4f tmp;
                    float *lp = Vector3::Lerp(&tmp.x, &pCur->x, &pTgt->x, v);
                    _mm_store_ps(&pCur->x, _mm_load_ps(lp));
                    Quaternion *o2 = &cameraOrientation;
                    Quaternion *q = Quaternion::Slerp((Quaternion *)&tmp, o2, &cameraTargetOrientation, v);
                    o2->x = q->x;
                    o2->y = q->y;
                    o2->z = q->z;
                    o2->w = q->w;
                    g_clientExoApp->gameModeController->cameraRig->SetPosition(&cameraPosition, 0.0f, 0);
                    g_clientExoApp->gameModeController->cameraRig->SetOrientation(&cameraOrientation, 0.0f, false);
                }
            }
        }
        CCModule *module = g_clientExoApp->GetModule();
        module->overrideArea->Update(dt);
    }
    VfxManager::Get()->Update(dt, true);
    g_lodManager.Update(dt);
    if (commands.InlineSize() != 0)
    {
        CommandAt0(commands)->Execute();
        if (!CommandAt0(commands)->busy)
        {
            if (lastMorph == CommandAt0(commands))
                lastMorph = 0;
            Command *c = CommandAt0(commands);
            if (c)
                delete c;
            commands.RemoveAt(0);
        }
    }
}

// FUNCTION: 0x007B5170 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

namespace
{
template <class T> struct PointerArrayAccess
{
    static __forceinline bool IsValid(T *v, int i)
    {
        return i >= 0 && i < SmartData::IndexedPointerObjectTraits<T>::Count(v);
    }
    static __forceinline void *Get(T *v, unsigned int i)
    {
        return SmartData::IndexedPointerObjectTraits<T>::GetAt(v, i);
    }
};

template <class E> struct PointerArrayAccess<ECBase::ECDynArray<E> >
{
    static __forceinline bool IsValid(ECBase::ECDynArray<E> *v, int i)
    {
        return i >= 0 && i < (int)v->size();
    }
    static __forceinline void *Get(ECBase::ECDynArray<E> *v, unsigned int i)
    {
        E *p = v->GetOrDefault(i);
        if (*p != 0)
            return static_cast<SmartData::IAttribute *>(*p);
        return (void *)0;
    }
};
} // namespace

template <class A> void *SmartData::IndexedPointerMemberLookup<A>::GetMemberName(A *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

template <class T> void *SmartData::PointerArrayMemberIteratorImpl<T>::GetValue()
{
    return PointerArrayAccess<T>::Get(view, index);
}

template <class T> bool SmartData::PointerArrayMemberIteratorImpl<T>::IsValid()
{
    return PointerArrayAccess<T>::IsValid(view, index);
}

template <class T> void *SmartData::ArrayMemberIteratorImpl<T>::GetValue()
{
    return (void *)&(*container)[index];
}

template <class T> bool SmartData::ArrayMemberIteratorImpl<T>::IsValid()
{
    return index >= 0 && index < (int)container->size();
}

// FUNCTION: 0x007B5200 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >::GetMemberName

// FUNCTION: 0x007B5280 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007B52A0 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007B52D0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >::GetValue

// FUNCTION: 0x007B6690 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x007B6710 SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::GetMemberName

// FUNCTION: 0x007B67D0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007B67F0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x007B6820 SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::GetValue

// FUNCTION: 0x007B68C0 std::operator==<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x007B6950 ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator==

// FUNCTION: 0x007B6970 ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator!=

// FUNCTION: 0x007B6EC0
template <>
ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                        SmartData::ObserverNotification> >::
    ECDynArray(
        const ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification> > &other)
{
    static_cast<std::vector<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                 SmartData::ObserverNotification> > &>(*this)
        .operator=(other);
}

// FUNCTION: 0x007B6F20
template <>
ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                        SmartData::ObserverNotification> > &
ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                        SmartData::ObserverNotification> >::
operator=(const ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                        SmartData::ObserverNotification> > &other)
{
    static_cast<std::vector<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                 SmartData::ObserverNotification> > &>(*this)
        .operator=(other);
    return *this;
}

// CharData declares no destructor: the compiler-generated one (no vftable
// stores, as in the exe) is emitted here.
// FUNCTION: 0x007B6FD0 GUI::GUIPaperdoll::CharData::~CharData

// FUNCTION: 0x007B70C0
bool GUI::GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage *msg)
{
    typedef Map<unsigned int, unsigned int> AttributeMap;
    AttributeMap::Iterator lookup;
    {
        AttributeMap::Iterator tmp = tree.TryFind(msg->attributeId);
        lookup = tmp;
    }
    if (!lookup.valid)
    {
        std::pair<const unsigned int, unsigned int> entry(msg->attributeId, msg->attributeDelta);
        tree.entries.insert(entry);
        return true;
    }
    AttributeMap::Tree::iterator &it = lookup.it;
    unsigned int &assigned = it->second;
    assigned = msg->attributeDelta + it->second;
    if (!it->second)
        tree.entries.erase(it);
    return true;
}

// FUNCTION: 0x007B7720 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007B77A0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007B7820 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x007B7860 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x007B7960 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x007B79D0
void GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAttributeMessage()
{
    CharGenAssignAttributeHandler *h = new CharGenAssignAttributeHandler;
    if ((CharGenAssignAttributeMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAttributeMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAttributeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CharGenAssignAttributeMessage::s_classInfo, h);
}

// From src/GUI/0x007B7A60_GUI_GUIPaperdoll_CharData_CharData.cpp
// FUNCTION: 0x007B7A60
GUI::GUIPaperdoll::CharData::CharData()
    : a58(0), a68(0), a78(0), a88(0), a98(ECBase::ECString()),
      aC0(ECBase::ECDynArray<SmartData::Attribute<unsigned int> >(0)),
      aDC(ECBase::ECDynArray<SmartData::Attribute<int> >(0)), aF8(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
      a114(ECBase::ECDynArray<SmartData::Attribute<float> >(0)), a130(ECBase::ECString())
{
    AddNamedMember(L"Gender", &a58);
    AddNamedMember(L"Race", &a68);
    AddNamedMember(L"Class", &a78);
    AddNamedMember(L"Background", &a88);
    AddNamedMember(L"Name", &a98);
    AddNamedMember(L"AttributeIDs", &aC0);
    AddNamedMember(L"AttributePoints", &aDC);
    AddNamedMember(L"Abilities", &aF8);
    AddNamedMember(L"Filename", &a130);
}

// From src/GUI/0x007B7FE0_GUI_GUIPaperdoll_CharData_CharData_constCharData.cpp
// FUNCTION: 0x007B7FE0
GUI::GUIPaperdoll::CharData::CharData(const CharData &other)
    : a58(other.a58), a68(other.a68), a78(other.a78), a88(other.a88), a98(other.a98), aC0(other.aC0), aDC(other.aDC),
      aF8(other.aF8), a114(other.a114), a130(other.a130)
{
    AddNamedMember(L"Gender", &a58);
    AddNamedMember(L"Race", &a68);
    AddNamedMember(L"Class", &a78);
    AddNamedMember(L"Background", &a88);
    AddNamedMember(L"Name", &a98);
    AddNamedMember(L"AttributeIDs", &aC0);
    AddNamedMember(L"AttributePoints", &aDC);
    AddNamedMember(L"Abilities", &aF8);
    AddNamedMember(L"Filename", &a130);
}

// FUNCTION: 0x007B8470
void GUI::GUIPaperdoll::Refresh(void *hero, bool loadPreset, bool noPoseSync)
{
    CCCreature *source = (CCCreature *)hero;
    creatureRequestId++;
    sourceCreature = source;
    if (hero != 0)
    {
        if (g_clientExoApp->gameModeController->GetGameMode() == 0xb)
        {
            source->modelBuildAllowed = false;
        }
        if (loadPreset)
        {
            ResetMorphEditor();
            headPreset = 0.0f;
            int race = GetHeroRaceGenderIndex();
            void *cfg = CharGenMorphConfig::Get();
            ECBase::ECDynArray<ECBase::ECString> *presets =
                (ECBase::ECDynArray<ECBase::ECString> *)((char *)cfg + (race + 1) * 16);
            ECBase::ECString *name = (ECBase::ECString *)presets->At((unsigned int)headPreset);
            LoadHeadPresetByName(name);
            ReadSlidersFromRecipe();
            KeepNonSliderTargets();
            if (lister2d0 != 0)
            {
                lister2d0->_purecall();
            }
            commands.push_back(new CommandCreateMorph(creatureRequestId, source, this));
        }
        hero = new CommandCreateCreature(creatureRequestId, source, this, loadPreset, noPoseSync);
        commands.push_back((Command *)hero);
    }
}

// FUNCTION: 0x007B8600
void GUI::GUIPaperdoll::RefreshPaperCreature(CAppearance *appearance)
{
    if (!appearance && sourceCreature)
    {
        appearance = sourceCreature->appearance;
        ResetMorphEditor();
    }

    if (!paperCreature.Get() || !sourceCreature)
        return;

    if (paperCreature.Get()->HasAnimationModel())
        paperCreature.Get()->ResetVisualState();

    GraphicsStructures::Object *previous = static_cast<GraphicsStructures::Object *>(
        static_cast<Graphics::IBaseObject *>(paperCreature.Get()->CCObject::GetCurrentModel()));
    if (previous)
        previous->ClearMorph();

    paperCreature.Get()->SetUnavailableLevels(0xE);
    paperCreature.Get()->SetModelLodLevel(0);
    paperCreature.Get()->LoadAppearance(reinterpret_cast<int>(appearance), false, false, true);

    GraphicsStructures::Object *model = static_cast<GraphicsStructures::Object *>(
        static_cast<Graphics::IBaseObject *>(paperCreature.Get()->CCObject::GetCurrentModel()));
    if (p84)
        model->DetachFromPhysicsScene(p84->GetPhysicsScene(0));
    {
        Math::Vector4f origin(0.0f, 0.0f, 0.0f);
        model->SetPlaceXYZ(&origin.x);
    }
    model->SetOrientation(&creatureOrientation);

    ECBase::ECDynArray<ECBase::ECString> names;
    CCCreature *creature = paperCreature.Get();
    if (creature->appearance != appearance)
    {
        appearance->HeadModels(&names, false, true);
        if (names.size() < 6)
            names.resize(6);
        morphRecipe->names = names;
    }

    if (p84)
    {
        paperCreature.Get()->ResetFade();
        CCCreature *sceneCreature = paperCreature.Get();
        sceneCreature->AddToScene(p84);
    }
    static_cast<GraphicsStructures::Object *>(
        static_cast<Graphics::IBaseObject *>(paperCreature.Get()->CCObject::GetCurrentModel()))
        ->SetFlagBits(0x2000);
    BuildTattooList(&tattoos);
}

// FUNCTION: 0x007B8870
void GUI::GUIPaperdoll::RefreshSourceCreature()
{
    Refresh(sourceCreature, false, false);
}

// FUNCTION: 0x007B8880
bool GUI::GUIPaperdoll::HandleMessage_EquipmentChangedMessage(void *msg)
{
    typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                                 SmartData::ObserverNotification>
        SelAttr;
    int owned = 0;
    volatile unsigned int local = 0;
    int raw[4];
    DragonAgeGUISystem *gui = (DragonAgeGUISystem *)(*(CClientExoApp *volatile *)&g_clientExoApp)->guiSystem;
    SelAttr *attr;
    if (gui != 0)
    {
        attr = &gui->selectedChar;
    }
    else
    {
        local = 0xffffffff;
        attr = new (raw) SelAttr((const unsigned int &)local);
        owned = 1;
    }
    unsigned int id = attr->Get();
    if (owned & 1)
    {
        ((SelAttr *)raw)->SelAttr::~SelAttr();
    }
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        Refresh(creature, false, false);
    }
    return true;
}

// FUNCTION: 0x007B8900
bool GUI::GUIPaperdoll::HandleMessage_CharGenAssignAbilityMessage(void *param_1)
{
    int *abilityId = &static_cast<CharGenAssignAbilityMessage *>(param_1)->abilityId;
    if (*abilityId < 0)
    {
        vecF0.RemoveValue(-*abilityId);
        return true;
    }
    if (!vecF0.VectorContains(*abilityId))
    {
        vecF0.push_back(*abilityId);
    }
    return true;
}

// FUNCTION: 0x007B8950
void GUI::CopyEquipmentToPaperCreature(GraphicsStructures::Object *src, GraphicsStructures::Object *prev,
                                       CCCreature *creature)
{
    if (src && prev && creature)
    {
        ECBase::ECDynArray<CCVisualEffect *> effects(0);
        VfxManager::Get()->CollectEffectsOfObject(src->slot15(), &effects);
        if (effects.size() > 0)
        {
            C2DASource *table = g_rules->gdaStore->FindTable(8);
            if (table)
            {
                ECBase::ECDynArray<int> ids(0);
                unsigned hash = ECBase::ECString(L"ShowInPaperdoll").ToLowerAscii().Crc32();
                for (unsigned i = 0; i < effects.size(); ++i)
                {
                    unsigned char flag;
                    unsigned rowId = effects[i]->row;
                    if (table->GetBoolByRowId(rowId, hash, &flag) && flag)
                    {
                        CCVisualEffect *fx = *static_cast<CCVisualEffect **>(effects.At(i));
                        int id = fx->row;
                        ids.push_back(id);
                    }
                }
                if (creature->appearance->appearanceType == 0x1c)
                {
                    ids.push_back(10);
                }
                if (ids.size() > 0)
                {
                    int obj = creature->CGameObject_data.Get();
                    VfxManager::Get()->DuplicateAttachedEffects(src, prev, obj, &ids);
                    effects.resize(0);
                    VfxManager::Get()->CollectEffectsOfObject(prev->slot15(), &effects);
                    for (unsigned i = 0; i < effects.size(); ++i)
                    {
                        if (effects[i]->CCObject::GetCurrentModel())
                        {
                            CCVisualEffect **p = i < effects.size() ? effects.RawFirst() + i
                                                                    : &ECBase::ECDynArray<CCVisualEffect *>::s_default;
                            Graphics::IBaseObject *model =
                                static_cast<Graphics::IBaseObject *>((*p)->CCObject::GetCurrentModel());
                            model->SetFlagBits(0x3020);
                            for (unsigned j = 0;; ++j)
                            {
                                p = i < effects.size() ? &effects.ElementAt(i)
                                                       : &ECBase::ECDynArray<CCVisualEffect *>::s_default;
                                if (j >= GetEffectObject(*p)->emitters.size())
                                    break;
                                p = i < effects.size() ? effects.RawFirst() + i
                                                       : &ECBase::ECDynArray<CCVisualEffect *>::s_default;
                                GraphicsStructures::ObjectNodeEmitter *emitter = GetEffectObject(*p)->emitters[j];
                                if (emitter->emitType == 1)
                                {
                                    if (emitter->vf2C())
                                    {
                                        Graphics::IRenderableNode *node = emitter->vf2C();
                                        unsigned flags = node->flags;
                                        node->flags = flags | 0x200;
                                        if (node->flags != flags)
                                            node->SyncUmbraProperties(flags);
                                    }
                                }
                                else
                                    emitter->Update(true, 2.0f);
                            }
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x007B8D10
void GUI::GUIPaperdoll::Teardown()
{
    if (screenshotPaperdoll != 0)
    {
        delete screenshotPaperdoll;
        screenshotPaperdoll = 0;
    }
    if (sync310.target != 0)
    {
        sync310.MakeWeak();
    }
    if (paperCreature.Get() != 0)
    {
        if (paperCreature.Get()->HasAnimationModel())
        {
            paperCreature.Get()->ResetVisualState();
        }
        if (flag6C != 0)
        {
            CCCreature *o = paperCreature.Get();
            if (o != 0)
            {
                delete o;
            }
        }
        paperCreature.Set(0);
    }
    if (obj74 != 0)
    {
        if (p84 != 0)
        {
            p84->RemoveObject(obj74, false);
        }
        if (obj74 != 0)
        {
            delete obj74;
        }
        obj74 = 0;
    }
    if (obj70 != 0)
    {
        if (p84 != 0)
        {
            p84->RemoveObject(obj70, false);
        }
        if (obj70 != 0)
        {
            delete obj70;
        }
        obj70 = 0;
    }
    if (p84 != 0 && paperdollMode != 1)
    {
        g_graphics->RemoveOffscreenScene(p84);
        EclipseGame::Get()->DestroyScene(p84);
    }
    p84 = 0;
    if (p80 != 0)
    {
        Renderer::Renderer::Destroy(p80);
        p80 = 0;
    }
    if (sceneCamera != 0)
    {
        sceneCamera = 0;
    }
    if (paperdollMode == 1)
    {
        CCModule *m = g_clientExoApp->GetModule();
        if (m != 0)
        {
            m = g_clientExoApp->GetModule();
            if (m->overrideArea->sceneActive != 0)
            {
                g_clientExoApp->GetModule()->overrideArea->RestorePreviousActive();
            }
        }
    }
    tree.entries.clear();
    vecF0.Clear(false);
}

// FUNCTION: 0x007B8ED0
void __fastcall GUI::WriteHeroStatsXml(GUIPaperdoll *paperdoll)
{
    ECBase::ECString filePath;
    WriteHeroStats(filePath);
}

static __forceinline void CopyXYZ(Math::Vector4f &dest, const Math::Vector4f &src)
{
    dest.x = src.x;
    dest.y = src.y;
    dest.z = src.z;
}

static __forceinline void CopyMorphSettings(GUI::GUIPaperdoll &dest, const GUI::GUIPaperdoll &source)
{
    // The executable copies all 50 morph settings in one block.
    const size_t begin = offsetof(GUI::GUIPaperdoll, mouthHeight);
    const size_t end = offsetof(GUI::GUIPaperdoll, tattoos);
    memcpy(&dest.mouthHeight, &source.mouthHeight, end - begin);
}

// FUNCTION: 0x007BA7F0
void GUI::GUIPaperdoll::ReadCharFile(void *fileName, CharData *out)
{
    const ECBase::ECString &name = *static_cast<const ECBase::ECString *>(fileName);
    Resources resource = Resources::Find(name, DAT_00AF046C);
    if (!resource.resource)
        return;
    unsigned int size = resource.Size();
    Gff4::ImageView image(resource.Data(), size);
    if (!image.IsValid())
        return;
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    Gff4::StructReader character = root.GetStructField(FindField(root, Gff4::FieldId::CharApp));

    out->a58.Set(ReadByteById(character, Gff4::FieldId::CharGender, 0));
    out->a68.Set(ReadDwordById(character, Gff4::FieldId::CharRace, 0));
    out->a78.Set(ReadDwordById(character, Gff4::FieldId::CharClass, 0));
    out->a88.Set(ReadDwordById(character, Gff4::FieldId::CharBack, 0));
    out->a98.Set(character.ReadWStringById(Gff4::FieldId::CharName, ECBase::ECString()));

    Gff4::ListReader attributes = ReadListById(character, Gff4::FieldId::CharAttributes);
    if (attributes.first)
    {
        const unsigned int *count = attributes.first;
        ECBase::ECDynArray<SmartData::Attribute<unsigned int> > *ids = out->aC0.GetValueAddress();
        ECBase::ECDynArray<SmartData::Attribute<int> > *points = out->aDC.GetValueAddress();
        for (unsigned int i = 0; i < (count ? *count : 0); ++i, count = attributes.first)
        {
            Gff4::StructReader element = attributes.GetStructElement(i);
            if (element.dataPtr)
            {
                unsigned int id = 0;
                int point = 0;
                id = ReadDwordById(element, Gff4::FieldId::CharAttributeID, id);
                point =
                    ReadDwordById(element, Gff4::FieldId::CharAttributePoints, reinterpret_cast<unsigned int &>(point));
                ids->push_back(id);
                points->push_back(point);
            }
        }
        out->aC0.NotifyObservers();
        out->aDC.NotifyObservers();
    }
    ReadUniqueInts(character, Gff4::FieldId::CharAbilities, out->aF8);
    ReadUniqueFloats(character, Gff4::FieldId::CharPortrait, out->a114);
    out->a130.Set(name);
}

// FUNCTION: 0x007BAE00 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// From src/Resources/0x007BAE90_Gff4_FlatFile_WriteUIntList.cpp
// FUNCTION: 0x007BAE90
unsigned int Gff4::FlatFile::WriteUIntList(unsigned int count, void *data)
{
    if (count == 0)
    {
        return (unsigned int)-1;
    }
    unsigned int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0x80000005));
    return r;
}

// Keeping the matched FlatFile/FlatRef inline-header bodies visible lets VC8
// prove stack-local string/scalar pointers passed by address do not escape.
inline __declspec(noinline) int Gff4::FlatFile::AddString(void *name)
{
    wchar_t *s = *static_cast<wchar_t **>(name);
    if (s == 0 || *s == L'\0')
    {
        return -1;
    }
    ECBase::ECString key(s);
    unsigned int result;
    if (strings.Contains(key))
    {
        unsigned int *v = &strings.GetOrDefault(key);
        return *v;
    }
    wchar_t *data = *static_cast<wchar_t **>(name);
    unsigned int r = AppendData(2, 2, data, true, wcslen(data) + 1);
    unsigned int value = r;
    refs.insert(RefMap::value_type(r, 0xE));
    strings.Insert(key, value);
    result = r;
    return result;
}

inline __declspec(noinline) void Gff4::FlatRef::SetDwordField(void *field, const unsigned int *v)
{
    if (field)
    {
        unsigned int *p = static_cast<unsigned int *>(GetFieldPtr(field));
        *p = *v;
    }
}

inline __declspec(noinline) void Gff4::FlatRef::SetByteField(void *fieldRef, const unsigned char *value)
{
    if (fieldRef != 0)
    {
        unsigned char *p = static_cast<unsigned char *>(GetFieldPtr(fieldRef));
        *p = *value;
    }
}

static __forceinline void Add(Gff4::Template &record, unsigned id, const unsigned &type)
{
    record.AddField(id, Gff4::FieldType(type));
}

static __forceinline void SetString(Gff4::FlatRef &ref, unsigned id, const ECBase::ECString &text)
{
    ref.SetStringField(id, const_cast<ECBase::ECString *>(&text));
}

static __forceinline void WriteString(Gff4::FlatRef &ref, unsigned id, const ECBase::ECString &text)
{
    Gff4::Field *field = FindField(ref, id);
    const wchar_t *chars = text.c_str();
    if (field)
        ref.SetOffsetField(field, ref.file->AddString(&chars));
}

static __forceinline void SetOffset(Gff4::FlatRef &ref, unsigned id, unsigned offset)
{
    ref.SetOffsetField(FindField(ref, id), offset);
}

static __forceinline void SetDword(Gff4::FlatRef &ref, unsigned id, const unsigned &value)
{
    ref.SetDwordField(FindField(ref, id), &value);
}

static __forceinline void SetFloat(Gff4::FlatRef &ref, unsigned id, const float &value)
{
    ref.SetFloatField(FindField(ref, id), &value);
}

static __forceinline void ListElement(Gff4::FlatFile &file, unsigned offset, unsigned index, Gff4::FlatRef &storage,
                                      Gff4::FlatRef &out)
{
    Gff4::FlatListRef *list = static_cast<Gff4::FlatListRef *>(file.GetOffsetFirstRefAt(&storage, offset));
    Gff4::TemplateView view;
    unsigned stride = list->file->GetTemplateView(&view, list->index)->GetStructSize();
    out.Set(list->file, list->index, list->offset + 4 + stride * index);
}

static __forceinline void SetVector(Gff4::FlatRef &ref, unsigned id, const Math::VectorUA4f *source)
{
    Math::Vector4f value;
    if (!source)
        memset(&value, 0, sizeof(value));
    else
        memcpy(&value, source, sizeof(value));
    ref.SetVector4Field(reinterpret_cast<Gff4::FieldRef *>(FindField(ref, id)), &value.x);
}

typedef Map<unsigned, unsigned> AbilityMap;

static __forceinline AbilityMap::Iterator BeginAttributes(const AbilityMap &map)
{
    AbilityMap::Iterator first((AbilityMap::Iterator::UninitTag()));
    if (map.entries.size() == 0)
        first.valid = false;
    else
    {
        first.it = const_cast<AbilityMap::Tree &>(map.entries).begin();
        first.valid = true;
    }
    return first;
}

static __forceinline bool TryGetAttributeElement(Gff4::FlatFile &file, unsigned offset,
                                                 const std::map<unsigned, unsigned> &entries, unsigned index,
                                                 Gff4::FlatRef &element)
{
    if (index >= entries.size())
        return false;
    Gff4::FlatListRef listStorage;
    Gff4::TemplateView strideView;
    static_cast<Gff4::FlatListRef *>(file.GetOffsetFirstRefAt(&listStorage, offset))
        ->GetElement(element, index, strideView);
    return true;
}

// FUNCTION: 0x007BAF70
void GUI::GUIPaperdoll::RegisterHandler_EquipmentChangedMessage()
{
    EquipmentChangedHandler *h = new EquipmentChangedHandler;
    if ((EquipmentChangedMessage::GetType::s_guard & 1) == 0)
    {
        EquipmentChangedMessage::GetType::s_guard |= 1;
        EquipmentChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &EquipmentChangedMessage::s_classInfo, h);
}

// The exe shares these with other identical folded functions (0x005C5E80, 0x005BDCF0).
bool IsLogSuppressed();

void ProfileLoadTag(int);

void OnlineDebugOutput(int, const char *);

// FUNCTION: 0x007BAFF0
void GUI::GUIPaperdoll::RegisterHandler_CharGenAssignAbilityMessage()
{
    CharGenAssignAbilityHandler *h = new CharGenAssignAbilityHandler;
    if ((CharGenAssignAbilityMessage::GetType::s_guard & 1) == 0)
    {
        CharGenAssignAbilityMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenAssignAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &CharGenAssignAbilityMessage::s_classInfo, h);
}

// FUNCTION: 0x007BB080
void GUI::GUIPaperdoll::ShutdownInstance()
{
    Teardown();
}

// FUNCTION: 0x007BB090
bool GUI::GUIPaperdoll::HandleMessage_LoadSeededCharactersMessage(void *)
{
    ECBase::ECDynArray<CharData *> *characters = attr100.GetValueAddress();
    characters->DestroyAll(false);
    GUICharGen *scene = static_cast<GUICharGen *>(g_clientExoApp->guiSystem->Scene(1));
    if (scene && scene->paperdoll110)
    {
        DirectoryList files((ECFileAccess::DirectoryEntry()));
        ECBase::ECString directory(
            ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"SEEDEDCHARACTERS")));
        ECFileAccess::FindFiles(directory, "*.chr", files, true);
        DirectoryList::Cursor cursor;
        files.front(&cursor);
        const unsigned int count = files.size();
        AddSeededSource(L"SEEDEDCHARACTERS:");
        for (unsigned int i = 0; i < count; ++i)
        {
            CharData character;
            ECFileAccess::DirectoryEntry &entry = cursor.second ? *cursor.first : files.defaultValue;
            ReadCharFile(&entry.name, &character);
            AppendCharacter(*characters, new CharData(character));
            files.GetNext(&cursor);
        }
        ECResMan::Manager()->ReleaseSource(static_cast<const ECBase::ECString &>(L"SEEDEDCHARACTERS:"));
    }
    attr100.NotifyObservers();
    return true;
}

// FUNCTION: 0x007BB3A0
bool GUI::GUIPaperdoll::HandleMessage_UpdatePaperDollFromSeededCharacterMessage(void *msg)
{
    ECBase::ECDynArray<CharData *> *seeded = attr100.GetValueAddress();
    GUICharGen *cg;
    if (((unsigned int *)msg)[1] < seeded->size())
    {
        IGUISystem *gs = g_clientExoApp->guiSystem;
        cg = dynamic_cast<GUICharGen *>(gs->Scene(1));
        if (cg != 0 && cg->paperdoll110 != 0)
        {
            CharData charData;
            {
                ECBase::ECString name(L"SEEDEDCHARACTERS:");
                ECResMan::Manager()->AddSource(&name, false, 40000, 0, 0, 1, 0);
            }
            GUIPaperdoll::ReadCharFile(
                (*static_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))->a130.GetValueAddress(), &charData);
            CharGenSelectGenderMessage gender;
            gender.genderId = charData.a58.Get();
            GUIPaperdoll *p = cg->paperdoll110;
            CCCreature *q = p->sourceCreature;
            gender.creatureId = q->CGameObject_data.Get();
            gender.previousGenderId = 0;
            gender.rebuildPaperdoll = 0;
            cg->HandleMessage_CharGenSelectGenderMessage((int *)&gender);

            CharGenSelectRaceMessage race;
            p = cg->paperdoll110;
            q = p->sourceCreature;
            race.creatureId = q->CGameObject_data.Get();
            race.raceId = charData.a68.Get();
            race.previousRaceId = 0;
            race.rebuildPaperdoll = 0;
            cg->HandleMessage_CharGenSelectRaceMessage((int *)&race);

            CharGenSelectClassMessage cls;
            p = cg->paperdoll110;
            q = p->sourceCreature;
            cls.creatureId = q->CGameObject_data.Get();
            cls.classId = charData.a78.Get();
            cls.previousClassId = 0;
            cls.rebuildPaperdoll = 0;
            cg->HandleMessage_CharGenSelectClassMessage((int *)&cls);

            CharGenSelectBackgroundMessage bg;
            p = cg->paperdoll110;
            q = p->sourceCreature;
            bg.creatureId = q->CGameObject_data.Get();
            bg.backgroundId = charData.a88.Get();
            bg.previousBackgroundId = 0;
            bg.rebuildPaperdoll = 1;
            cg->HandleMessage_CharGenSelectBackgroundMessage((int *)&bg);

            GUIPaperdoll *pd = cg->paperdoll110;
            pd->LoadHeadFromCharFile(
                (*static_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))->a130.GetValueAddress());

            ECBase::ECDynArray<SmartData::Attribute<float> > *attrs = charData.a114.GetValueAddress();
            if (attrs->RawFirst() != 0 && attrs->size() >= 7)
            {
                this->SetPortraitLookUpDown(
                    ((SmartData::Attribute<float> *)(*static_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(0))
                        ->Get());
                this->SetPortraitTurnLeftRight(
                    ((SmartData::Attribute<float> *)(*static_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(1))
                        ->Get());
                this->SetPortraitCameraDistance(
                    ((SmartData::Attribute<float> *)(*static_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(2))
                        ->Get());
                this->SetPortraitMoveLeftRight(
                    ((SmartData::Attribute<float> *)(*static_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(3))
                        ->Get());
                this->SetPortraitMoveUpDown(
                    ((SmartData::Attribute<float> *)(*static_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(4))
                        ->Get());
                this->SetPortraitBackground(
                    ((SmartData::Attribute<float> *)(*static_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(5))
                        ->Get());
                this->SetPortraitExpression(
                    ((SmartData::Attribute<float> *)(*static_cast<CharData **>(seeded->At(((unsigned int *)msg)[1])))
                         ->a114.GetValueAddress()
                         ->At(6))
                        ->Get());
                this->SavePortraitSettingsToPlayerChar();
            }
            {
                ECBase::ECString name(L"SEEDEDCHARACTERS:");
                ECResMan::Manager()->ReleaseSource(name);
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007BB890
void GUI::GUIPaperdoll::Setup()
{
    unsigned index = 0;
    Teardown();
    if (paperdollMode == 1)
    {
        CCModule *module = g_clientExoApp->GetModule();
        p84 = module->overrideArea->scene;
        g_clientExoApp->gameModeController->cameraRig->SetCollisionMode(0, true);
        module = g_clientExoApp->GetModule();
        module->overrideArea->ActivateSavingPrevious();
        while (true)
        {
            module = g_clientExoApp->GetModule();
            unsigned count = static_cast<SharedCharacterStage *>(module->overrideArea)->GetObjectList().size();
            if (index >= count)
                break;
            module = g_clientExoApp->GetModule();
            CCWayPoint *waypoint = static_cast<SharedCharacterStage *>(module->overrideArea)->GetObjectList()[index];
            if (waypoint && waypoint->tagText == L"char_chargen")
            {
                float *angles = (float *)((char *)&waypoint->position + 0x10);
                creatureOrientation = Quaternion::FromYawPitchRoll(angles[0], angles[1], angles[2]);
                creaturePosition.v = waypoint->position.v;
                UpdateCamera(0);
                return;
            }
            ++index;
        }
        UpdateCamera(0);
        return;
    }
    if (renderTargetHandle.target == 0)
        return;
    Eclipse::IGraphicsInternal *graphics = g_graphics;
    p80 = Renderer::Renderer::CreateForTexture(Graphics::GetDirectDriver(),
                                               *(const Multithreading::SynchSafePointer<void> *)&renderTargetHandle);
    p80->SetClearColor(ClearColorInit(0.0f, 0.0f, 0.0f, 1.0f));
    SetRendererFlag7C(p80, false);
    p84 = g_graphics->CreateScene();
    sceneCamera = new GraphicsStructures::SceneCamera(CameraNamePtr(L"SceneCamera"), false, 0);
    SetSceneRenderer(p84, p80);
    p84->SetCamera(sceneCamera, true, true);
    obj70 = g_graphics->CreateModelNode(L"el_lr_new_day2", L"paperdoll_lightrig", 0, 0, 0);
    obj74 = g_graphics->CreateModelNode(L"el_lp_outside_day", L"paperdoll_lightprobe", 0, 0, 0);
    p84->AddObject(obj70, 1);
    p84->AddObject(obj74, 1);
    graphics->AddOffscreenScene(p84);
    UpdateCamera(0);
}

// FUNCTION: 0x007BBC70 std::_Tree<std::_Tmap_traits<unsigned int,Multithreading::SynchSafePointer<GraphicsStructures::Morph> > >::erase

// FUNCTION: 0x007BBD40 MessageFactoryRegistry::RegisterText<SetCameraPresetMessage>

// FUNCTION: 0x007BBE00
void GUI::GUIPaperdoll::RegisterHandler_LoadSeededCharactersMessage()
{
    LoadSeededCharactersHandler *h = new LoadSeededCharactersHandler;
    if ((LoadSeededCharactersMessage::GetType::s_guard & 1) == 0)
    {
        LoadSeededCharactersMessage::GetType::s_guard |= 1;
        LoadSeededCharactersMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &LoadSeededCharactersMessage::s_classInfo, h);
}

// FUNCTION: 0x007BBE80
void GUI::GUIPaperdoll::RegisterHandler_UpdatePaperDollFromSeededCharacterMessage()
{
    UpdatePaperDollFromSeededCharacterHandler *h = new UpdatePaperDollFromSeededCharacterHandler;
    if ((UpdatePaperDollFromSeededCharacterMessage::GetType::s_guard & 1) == 0)
    {
        UpdatePaperDollFromSeededCharacterMessage::GetType::s_guard |= 1;
        UpdatePaperDollFromSeededCharacterMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo,
                                                        &UpdatePaperDollFromSeededCharacterMessage::s_classInfo, h);
}

// FUNCTION: 0x007BBF80
void GUI::GUIPaperdoll::SetTextureHandle(Multithreading::SynchSafePointer<int> handlePtr)
{
    if (renderTargetHandle.target != 0)
    {
        renderTargetHandle.MakeWeak();
    }
    renderTargetHandle = handlePtr;
}

// FUNCTION: 0x007BBFF0
void GUI::GUIPaperdoll::SetMode(int mode)
{
    paperdollMode = mode;
    Setup();
}

// FUNCTION: 0x007BC080
inline GUI::HeadPreset::~HeadPreset()
{
}

// FUNCTION: 0x007BC110
void GUI::GUIPaperdoll::SetCreature(CCCreature *const source, bool loadHeadPreset, bool useCachedCreature, int arg)
{
    ResetMorphEditor();
    sourceCreature = source;
    if (source && p84)
    {
        if (useCachedCreature)
        {
            flag6C = false;
            bool alreadySelected = false;
            if (arg == 0 && creatureSelectionMode == 3)
                (volatile int &)arg = 3;
            creatureSelectionMode = arg;
            for (unsigned int i = 0; i < g_paperdollCreatures.size(); ++i)
            {
                if (PaperdollCreatureAt(i)->appearance->gender != source->appearance->gender)
                    continue;
                if (PaperdollCreatureAt(i)->appearance->dw54 != source->appearance->dw54)
                    continue;
                if (arg >= 3)
                {
                    CCCreatureStats *cachedStats = GetCreatureStats(g_paperdollCreatures[i])->Get();
                    CCCreatureStats *sourceStats = source->stats.Get();
                    if (cachedStats->GetClass() != sourceStats->GetClass())
                        continue;
                    cachedStats = GetCreatureStats(g_paperdollCreatures[i])->Get();
                    sourceStats = source->stats.Get();
                    if (cachedStats->GetBackground() != sourceStats->GetBackground())
                        continue;
                }
                if (paperCreature.Get() == g_paperdollCreatures[i])
                    alreadySelected = true;
                else
                {
                    RemovePaperCreature();
                    paperCreature.Set(g_paperdollCreatures[i]);
                }
                void *obj = paperCreature.Get()->CCObject::GetCurrentModel();
                GraphicsStructures::Object *model = obj ? (GraphicsStructures::Object *)((char *)obj - 8) : 0;
                arg = (int)paperCreature.Get();
                if (!(g_paperdollHeadMorphByCreature.GetOrDefault(*(unsigned int *)&arg) ==
                      *model->GetMorphSafePointer()))
                {
                    paperCreature.Get()->ResetVisualState();
                    model->ClearMorph();
                    arg = (int)paperCreature.Get();
                    CAppearance *appearance = paperCreature.Get()->appearance;
                    appearance->morphRef =
                        *(const Multithreading::SynchSafePointer<void> *)&g_paperdollHeadMorphByCreature.GetOrDefault(
                            *(unsigned int *)&arg);
                    paperCreature.Get()->SetAppearance(paperCreature.Get()->appearance, false, false, false);
                }
                else if (alreadySelected)
                    return;
                obj = paperCreature.Get()->CCObject::GetCurrentModel();
                model = obj ? (GraphicsStructures::Object *)((char *)obj - 8) : 0;
                ((Physics::ISimulatable *)((char *)model + 0xC))->DetachFromPhysicsScene(p84->GetPhysicsScene(0));
                paperCreature.Get()->ResetFade();
                paperCreature.Get()->AddToScene(p84);
                goto finish;
            }
            goto remove;
        }
        else
        {
            flag6C = true;
            creatureSelectionMode = arg;
            RemovePaperCreature();
            paperCreature.Set(new CCCreature(-1, 0, 1));
            CCCreature *src = sourceCreature;
            arg = src->appearance->appearanceType;
            CCCreature *target = paperCreature.Get();
            MovementController *movement = &target->movementController;
            movement->SetAppearanceType((unsigned short)arg, src->GetGender());
            unsigned int kind = sourceCreature->appearance->GetModelKind(0);
            paperCreature.Get()->CreateAnimBase(kind);
            struct
            {
                int a;
                int b;
            } key = {0, 11};
            paperCreature.Get()->scriptVariables.ForScript_SetLocalInt((const ScriptVariableKey *)&key, 1, 1, true);
            RefreshPaperCreature(0);
        }
    finish:
        paperCreature.Get()->SetTag(&g_paperCreatureTag);
        void *name = paperCreature.Get()->GetAnimation()->GetClipRootTreeName(1);
        if (name)
            paperCreature.Get()->GetAnimation()->SetBlendTreePriority(name, 0);
        paperCreature.Get()->Play(1, 1.0f, -1.0f, 1);
        if (paperdollMode == 1)
        {
            void *o = paperCreature.Get()->CCObject::GetCurrentModel();
            GraphicsStructures::Object *m = o ? (GraphicsStructures::Object *)((char *)o - 8) : 0;
            ((Graphics::IBaseObject *)((char *)m + 8))->SetPlaceXYZ(&creaturePosition.x);
            ((Graphics::IBaseObject *)((char *)m + 8))->SetOrientation(&creatureOrientation);
        }
        UpdateCamera(0);
        if (!useCachedCreature && loadHeadPreset)
            LoadHeadPreset(0.0f, true, false);
        return;
    }
remove:
    RemovePaperCreature();
}

// FUNCTION: 0x007BC600
void GUI::GUIPaperdoll::BindToMovie(void *movie)
{
    if (movie == 0)
    {
        SetTextureHandle(Multithreading::SynchSafePointer<int>(movie));
        return;
    }
    SetTextureHandle(((GuiMovie *)movie)->BindRenderTargetImage(L"paperdoll", renderTargetWidth, renderTargetHeight));
}

// FUNCTION: 0x007BC6C0
bool GUI::GUIPaperdoll::HandleMessage_UpdatePortraitMessage(void *msg)
{
    if (flagD9)
    {
        if (paperCreature.Get() != 0)
        {
            CCObject *obj = paperCreature.Get();
            void *m = obj->CCObject::GetCurrentModel();
            GraphicsStructures::Object *edi = m ? (GraphicsStructures::Object *)((char *)m - 8) : 0;
            CCCreature *c = paperCreature.Get();
            CAppearance *ebx = c->appearance;
            ebx->morphRef.operator=(*(const Multithreading::SynchSafePointer<void> *)edi->GetMorphSafePointer());
            CCCreature *u = paperCreature.Get();
            u->UpdatePortrait();
            Multithreading::SynchSafePointer<void> tmp(0);
            CCCreature *c2 = paperCreature.Get();
            CAppearance *ebx2 = c2->appearance;
            ebx2->morphRef.operator=(tmp);
        }
    }
    return true;
}

// FUNCTION: 0x007BC7B0
void GUI::GUIPaperdoll::Shutdown()
{
    IGUISystem *gs = g_clientExoApp->guiSystem;
    if (gs != 0)
    {
        GUICharGen *p = (GUICharGen *)gs->Scene(1);
        if (p != 0 && p->paperdoll110 != 0)
        {
            p->paperdoll110->RemovePaperCreature();
        }
    }
    g_paperdollCreatures.DeleteAllVirtual(0);
    g_paperdollHeadMorphByCreature.entries.clear();
    CharGen::ReleaseRims();
}

// FUNCTION: 0x007BC8E0
void GUI::GUIPaperdoll::RegisterHandler_UpdatePortraitMessage()
{
    UpdatePortraitHandler *h = new UpdatePortraitHandler;
    if ((UpdatePortraitMessage::GetType::s_guard & 1) == 0)
    {
        UpdatePortraitMessage::GetType::s_guard |= 1;
        UpdatePortraitMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(&s_classInfo, &UpdatePortraitMessage::s_classInfo, h);
}

// FUNCTION: 0x007BCAA0
GUI::GUIPaperdoll::~GUIPaperdoll()
{
    if (commands.InlineSize())
        commands[0]->Finish();
    commands.DeleteAllVirtual(false);
    Teardown();
    SetTextureHandle(Multithreading::SynchSafePointer<int>(0));
    attr100.GetValueAddress()->DestroyAll(false);
    attr100.NotifyObservers();
    delete headMorphModel;
    delete morphRecipe;
    delete morphSub2f8;
    s_pendingHeadMorph = 0;
}

// FUNCTION: 0x007BCD10
Messages::ClassInfo *GUI::GUIPaperdoll::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x007BCFB0 SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>

// FUNCTION: 0x007BD030
void GUI::GUIPaperdoll::RegisterTokens()
{
    RegisterTokenObject(L"Paperdoll", this);
    AddNamedMember(L"PaperCreature", &paperCreature);
    AddNamedMember(L"CameraMode", &attr144);
    AddNamedMember(L"SeededCharacters", &attr100);
    AddNamedMember(L"HasTattoo", &attr154);
    MessageFactoryRegistry::Get()->RegisterText<SetCameraPresetMessage>(L"SetCameraPresetMessage");
}

// FUNCTION: 0x007BD640
void GUI::GUIPaperdoll::RegisterMessageHandlers()
{
    GUIPaperdoll *self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_EquipmentChangedMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollLeftMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollRightMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_RotatePaperdollCameraMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_SetCameraPresetMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_UpdatePortraitMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAttributeMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAbilityMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_LoadSeededCharactersMessage();
    self = (GUIPaperdoll *)MessageRegistry::Get();
    self->RegisterHandler_UpdatePaperDollFromSeededCharacterMessage();
}

// FUNCTION: 0x007BD6C0 Map<unsigned int,Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::Map

// FUNCTION: 0x007BD760 Map<unsigned int,Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::~Map

// FUNCTION: 0x007BD8F0
void GUI::GUIPaperdoll::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        GUIPaperdoll::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x007BD920 Map<unsigned int,Multithreading::SynchSafePointer<GraphicsStructures::Morph> >::Insert

// FUNCTION: 0x007BDB90
template <>
ECBase::ECDynArray<GUI::HeadPreset::ModelWeight>::ECDynArray(
    const ECBase::ECDynArray<GUI::HeadPreset::ModelWeight> &other)
{
    static_cast<std::vector<GUI::HeadPreset::ModelWeight> &>(*this).operator=(other);
}

// FUNCTION: 0x007BDEE0
GUI::GUIPaperdoll::GUIPaperdoll(const GUIPaperdoll &other)
    : SmartObject(other), sourceCreature(other.sourceCreature), paperCreature(other.paperCreature),
      flag6C(other.flag6C), obj70(other.obj70), obj74(other.obj74), renderTargetHandle(other.renderTargetHandle),
      p80(other.p80), p84(other.p84), sceneCamera(other.sceneCamera), tokenObserver(other.tokenObserver),
      flagD8(other.flagD8), flagD9(other.flagD9), tree(other.tree), vecF0(other.vecF0), attr100(other.attr100),
      rotationSpeed(other.rotationSpeed), creatureOrientation(other.creatureOrientation),
      paperdollMode((CopyXYZ(creaturePosition, other.creaturePosition), other.paperdollMode)), attr144(other.attr144),
      attr154(other.attr154), cameraPitch(other.cameraPitch),
      cameraOrientation((CopyXYZ(cameraPosition, other.cameraPosition),
                         CopyXYZ(cameraTargetPosition, other.cameraTargetPosition),
                         CopyXYZ(cameraPivot, other.cameraPivot), other.cameraOrientation)),
      cameraTargetOrientation(other.cameraTargetOrientation), cameraBlendActive(other.cameraBlendActive),
      snapNextCameraPreset(other.snapNextCameraPreset), cameraBlendElapsed(other.cameraBlendElapsed),
      idleAnimationTimer(other.idleAnimationTimer), headMorphModel(other.headMorphModel), vec1D4(other.vec1D4),
      morphRecipe(other.morphRecipe), vec1E8(other.vec1E8), tattoos((CopyMorphSettings(*this, other), other.tattoos)),
      lister2d0(other.lister2d0), renderTargetWidth(other.renderTargetWidth),
      renderTargetHeight(other.renderTargetHeight), commands(other.commands), lastMorph(other.lastMorph),
      creatureRequestId(other.creatureRequestId), morphApplyRequestId(other.morphApplyRequestId),
      morphSub2f8(other.morphSub2f8), morphSub2fc(other.morphSub2fc), screenshotPaperdoll(other.screenshotPaperdoll),
      sync310(other.sync310), creatureSelectionMode(other.creatureSelectionMode)
{
}

// FUNCTION: 0x007BE420
SmartData::SmartObject *GUI::GUIPaperdoll::Clone()
{
    return new GUIPaperdoll(*this);
}

// FUNCTION: 0x007BE490
void GUI::GUIPaperdoll::WriteCharFile(const ECBase::ECString &path)
{
    using ECBase::ECDynArray;
    using ECBase::ECString;
    using Gff4::FlatFile;
    using Gff4::FlatRef;
    CCCreature *creature = sourceCreature;
    if (!creature || !creature->stats.Get() || !creature->appearance || !morphRecipe)
        return;

    BuildAndApplyHeadMorph(1);
    FlatFile file('RAHC', '1.0V');

    Gff4::Template model(' dom');
    Add(model, Gff4::FieldId::MorphModelName, 14);
    Add(model, Gff4::FieldId::MorphModelValue, 8);
    unsigned modelId = file.AddAlignedTemplate(&model);

    Gff4::Template material(' tam');
    Add(material, Gff4::FieldId::MorphMatNodeName, 14);
    Add(material, Gff4::FieldId::MorphMatParamName, 14);
    Add(material, Gff4::FieldId::MorphMatParamIndex, 5);
    Add(material, Gff4::FieldId::MorphMatParamValue, 8);
    unsigned materialId = file.AddAlignedTemplate(&material);

    Gff4::Template materialVector('4tam');
    Add(materialVector, Gff4::FieldId::MorphMatNodeName, 14);
    Add(materialVector, Gff4::FieldId::MorphMatParamName, 14);
    Add(materialVector, Gff4::FieldId::MorphMatParamIndex, 5);
    Add(materialVector, Gff4::FieldId::MorphMatParamVector, 12);
    unsigned materialVectorId = file.AddAlignedTemplate(&materialVector);

    Gff4::Template texture('4tam');
    Add(texture, Gff4::FieldId::MorphTexNodeName, 14);
    Add(texture, Gff4::FieldId::MorphTexParamName, 14);
    Add(texture, Gff4::FieldId::MorphTexName, 14);
    unsigned textureId = file.AddAlignedTemplate(&texture);

    Gff4::Template morph(' POM');
    Add(morph, Gff4::FieldId::MorphName, 14);
    Add(morph, Gff4::FieldId::MorphParts, 0x8000000e);
    Add(morph, Gff4::FieldId::MorphTintFileNames, 0x8000000e);
    Add(morph, Gff4::FieldId::MorphModelParams, modelId | 0xc0000000);
    Add(morph, Gff4::FieldId::MorphMatParams, materialId | 0xc0000000);
    Add(morph, Gff4::FieldId::MorphMatVecParams, materialVectorId | 0xc0000000);
    Add(morph, Gff4::FieldId::MorphTextures, textureId | 0xc0000000);
    unsigned morphId = file.AddAlignedTemplate(&morph);

    Gff4::Template ability('TLBA');
    Add(ability, Gff4::FieldId::CharAttributeID, 4);
    Add(ability, Gff4::FieldId::CharAttributePoints, 5);
    unsigned abilityId = file.AddAlignedTemplate(&ability);

    Gff4::Template appearance('RPPA');
    Add(appearance, Gff4::FieldId::CharGender, 0);
    Add(appearance, Gff4::FieldId::CharRace, 5);
    Add(appearance, Gff4::FieldId::CharClass, 5);
    Add(appearance, Gff4::FieldId::CharBack, 5);
    Add(appearance, Gff4::FieldId::CharName, 14);
    Add(appearance, Gff4::FieldId::CharAbilities, 0x80000005);
    Add(appearance, Gff4::FieldId::CharPortrait, 0x80000008);
    Add(appearance, Gff4::FieldId::CharAttributes, abilityId | 0xc0000000);
    unsigned appearanceId = file.AddAlignedTemplate(&appearance);

    Gff4::Template top(' POT');
    Add(top, Gff4::FieldId::CharMOP, morphId | 0x40000000);
    Add(top, Gff4::FieldId::CharApp, appearanceId | 0x40000000);
    Add(top, Gff4::FieldId::CharHeadName, 14);
    file.SetRootTemplate(&top);

    FlatRef morphRef;
    {
        FlatRef fields, listStorage;
        file.GetRootRef(&fields)->GetFieldRefById(reinterpret_cast<Gff4::FieldRef *>(&morphRef),
                                                  Gff4::FieldId::CharMOP);
        morphRef.SetStringField(Gff4::FieldId::MorphName, &ECString(L"Head_Morph"));
        morphRef.SetOffsetFieldById(
            Gff4::FieldId::MorphParts,
            file.CreateStringList(morphRecipe->names.size(), static_cast<const ECString *>(morphRecipe->names.At(0))));
        morphRef.SetOffsetFieldById(Gff4::FieldId::MorphTintFileNames,
                                    file.CreateStringList(morphRecipe->names2.size(),
                                                          static_cast<const ECString *>(morphRecipe->names2.At(0))));

        ECDynArray<HeadPreset::ModelWeight> &weights = morphRecipe->weights;
        if (weights.size() > 0)
        {
            unsigned offset = file.AllocStructArray(modelId, weights.size(), 0);
            morphRef.SetOffsetFieldById(Gff4::FieldId::MorphModelParams, offset);
            for (unsigned i = 0; i < morphRecipe->weights.InlineSize(); ++i)
            {
                FlatRef &element = fields;
                static_cast<FlatRef *>(file.GetOffsetFirstRefAt(&listStorage, offset))
                    ->GetStructListElement(&element, i);
                HeadPreset::ModelWeight *weight = static_cast<HeadPreset::ModelWeight *>(morphRecipe->weights.At(i));
                GraphicsStructures::ObjectBlueprint *blueprint =
                    static_cast<GraphicsStructures::ObjectBlueprint *>(weight->handle.Get());
                SetString(element, Gff4::FieldId::MorphModelName, blueprint->name);
                SetFloat(element, Gff4::FieldId::MorphModelValue,
                         static_cast<HeadPreset::ModelWeight *>(morphRecipe->weights.At(i))->weight);
            }
        }
        if (morphRecipe->values.size())
        {
            unsigned offset = file.AllocStructArray(materialId, morphRecipe->values.size(), 0);
            morphRef.SetOffsetFieldById(Gff4::FieldId::MorphMatParams, offset);
            for (unsigned i = 0; i < morphRecipe->values.size(); ++i)
            {
                FlatRef &element = listStorage;
                ListElement(file, offset, i, fields, element);
                SetString(element, Gff4::FieldId::MorphMatNodeName, morphRecipe->values[i].name);
                SetString(element, Gff4::FieldId::MorphMatParamName, morphRecipe->values[i].value);
                SetDword(element, Gff4::FieldId::MorphMatParamIndex,
                         reinterpret_cast<const unsigned &>(morphRecipe->values[i].component));
                SetFloat(element, Gff4::FieldId::MorphMatParamValue, morphRecipe->values[i].weight);
            }
        }
        if (morphRecipe->materials.size())
        {
            unsigned offset = file.AllocStructArray(materialVectorId, morphRecipe->materials.size(), 0);
            SetOffset(morphRef, Gff4::FieldId::MorphMatVecParams, offset);
            for (unsigned i = 0; i < morphRecipe->materials.size(); ++i)
            {
                FlatRef &element = listStorage;
                ListElement(file, offset, i, fields, element);
                WriteString(element, Gff4::FieldId::MorphMatNodeName, morphRecipe->materials[i].material);
                WriteString(element, Gff4::FieldId::MorphMatParamName, morphRecipe->materials[i].parameter);
                SetDword(element, Gff4::FieldId::MorphMatParamIndex, morphRecipe->materials[i].component);
                SetVector(element, Gff4::FieldId::MorphMatParamVector, &morphRecipe->materials[i].vector);
            }
        }
        if (morphRecipe->textures.size())
        {
            unsigned offset = file.AllocStructArray(textureId, morphRecipe->textures.size(), 0);
            SetOffset(morphRef, Gff4::FieldId::MorphTextures, offset);
            for (unsigned i = 0; i < morphRecipe->textures.size(); ++i)
            {
                FlatRef &element = listStorage;
                ListElement(file, offset, i, fields, element);
                WriteString(element, Gff4::FieldId::MorphTexNodeName, morphRecipe->textures[i].part);
                WriteString(element, Gff4::FieldId::MorphTexParamName, morphRecipe->textures[i].parameter);
                WriteString(element, Gff4::FieldId::MorphTexName, morphRecipe->textures[i].texture);
            }
        }
    }

    CAppearance *looks = sourceCreature->appearance;
    CCCreatureStats *stats = sourceCreature->stats.Get();
    FlatRef appearanceRef;
    {
        FlatRef storage;
        FlatRef *root = file.GetRootRef(&storage);
        root->GetFieldRef(&appearanceRef, FindField(*root, Gff4::FieldId::CharApp));
    }
    unsigned char gender = looks->gender;
    appearanceRef.SetByteField(FindField(appearanceRef, Gff4::FieldId::CharGender), &gender);
    SetDword(appearanceRef, Gff4::FieldId::CharRace, stats->GetRacialType());
    SetDword(appearanceRef, Gff4::FieldId::CharClass, stats->GetClass());
    SetDword(appearanceRef, Gff4::FieldId::CharBack, stats->GetBackground());
    CCCreature *namedCreature = sourceCreature;
    const ECString &name = *namedCreature->nameAttribute.GetValueAddress()->GetText();
    WriteString(appearanceRef, Gff4::FieldId::CharName, name);

    if (vecF0.size())
        SetOffset(appearanceRef, Gff4::FieldId::CharAbilities, file.WriteUIntList(vecF0.size(), &vecF0[0]));

    std::map<unsigned, unsigned> &entries = tree.entries;
    if (tree.entries.size() > 0)
    {
        unsigned offset = file.AllocStructArray(abilityId, entries.size(), 0);
        SetOffset(appearanceRef, Gff4::FieldId::CharAttributes, offset);
        const unsigned &defaultId = tree.key;
        const unsigned &defaultPoints = tree.defaultValue;
        AbilityMap::Iterator it = BeginAttributes(tree);
        FlatRef element;
        for (unsigned i = 0; TryGetAttributeElement(file, offset, entries, i, element); ++i)
        {
            SetDword(element, Gff4::FieldId::CharAttributeID, it.valid ? it.it->first : defaultId);
            SetDword(element, Gff4::FieldId::CharAttributePoints, it.valid ? it.it->second : defaultPoints);
            tree.Next(it);
        }
    }

    ECDynArray<float> portrait(0);
    portrait.push_back(GetPortraitLookUpDown());
    _ReadWriteBarrier();
    portrait.push_back(GetPortraitTurnLeftRight());
    _ReadWriteBarrier();
    portrait.push_back(GetPortraitCameraDistance());
    _ReadWriteBarrier();
    portrait.push_back(GetPortraitMoveLeftRight());
    _ReadWriteBarrier();
    portrait.push_back(GetPortraitMoveUpDown());
    _ReadWriteBarrier();
    portrait.push_back(GetPortraitBackground());
    _ReadWriteBarrier();
    portrait.push_back(GetPortraitExpression());
    SetOffset(appearanceRef, Gff4::FieldId::CharPortrait, file.AppendArray(portrait.size(), &portrait[0]));

    {
        int raceGender = GetHeroRaceGenderIndex();
        CharGenMorphConfig *config = CharGenMorphConfig::Get();
        ECDynArray<ECString> &presets = config->headPresets[raceGender];
        const ECString &preset = presets[static_cast<unsigned>(headPreset)];
        FlatRef root;
        WriteString(*file.GetRootRef(&root), Gff4::FieldId::CharHeadName, preset);
    }

    unsigned char *data;
    int size;
    file.BuildImage('  CP', &data, &size);
    FILE *output = _wfopen(path.c_str(), L"wb");
    if (output)
    {
        fwrite(data, 1, size, output);
        fclose(output);
    }
    WriteHeroStatsXml(this);
}

// FUNCTION: 0x007BFD80
GUI::HeadPreset::HeadPreset()
{
}

// FUNCTION: 0x007BFE10
GUI::GUIPaperdoll::GUIPaperdoll(int arg1, int arg2)
    : sourceCreature(0), paperCreature((CCCreature *)0), flag6C(0), obj70(0), obj74(0), renderTargetHandle(0), p80(0),
      p84(0), sceneCamera(0), tokenObserver((void *)&ScopedPathString(L"GUI.SelectedChar.Equipment").get(),
                                            new EquipmentChangedMessage(), this),
      flagD9(1), vecF0(0), attr100(ECBase::ECDynArray<CharData *>(0)), rotationSpeed(25.0f),
      creatureOrientation(Quaternion::FromYawPitchRoll(30.0f, 0.0f, 0.0f)), creaturePosition(0.0f, 0.0f, 0.0f),
      paperdollMode(0), attr144((int)0), attr154(false), cameraPitch(GUI::GUIPaperdoll::s_initialCameraPitch),
      cameraPosition(0.0f, 0.0f, 0.0f), cameraTargetPosition(0.0f, 0.0f, 0.0f), cameraPivot(0.0f, 0.0f, 0.0f),
      cameraOrientation(0.0f, 0.0f, 0.0f, 1.0f), cameraTargetOrientation(0.0f, 0.0f, 0.0f, 1.0f), cameraBlendActive(0),
      snapNextCameraPreset(1), cameraBlendElapsed(0.0f), idleAnimationTimer((float)((unsigned int)rand() % 40u) + 10.0),
      headMorphModel(0), vec1D4(0), morphRecipe(0), vec1E8(0), tattoos(0), lister2d0(0), renderTargetWidth(arg1),
      renderTargetHeight(arg2), commands(0), lastMorph(0), creatureRequestId(0), morphApplyRequestId(0), morphSub2f8(0),
      morphSub2fc(0), screenshotPaperdoll(0), sync310(0), creatureSelectionMode(0)
{
    memset(&mouthHeight, 0, 200);
    ResetMorphEditor();
}

// FUNCTION: 0x007C0190
void GUI::GUIPaperdoll::UpdateCharGenScreenshot()
{
    static unsigned s_screenshotIndex;
    if (paperCreature.Get() != 0)
    {
        if (screenshotPaperdoll == 0)
        {
            WideStringStream ss;
            {
                ss.stream.clear();
                ss.stream << L"CharGenScreenshot";
                unsigned value = s_screenshotIndex;
                s_screenshotIndex = value + 1;
                ss.stream.clear();
                ss.stream << value;
                reinterpret_cast<TexManager::TextureManager::TexturePtr &>(sync310) =
                    TexManager::TextureManager::Get()->CreateRenderTarget(AsECStringPtr(ss.str()), 0x100, 0x200, 1, 3,
                                                                          0, 1, 0);
            }
            if (sync310.target == 0)
            {
                return;
            }
            screenshotPaperdoll = new GUIPaperdoll(-1, -1);
            screenshotPaperdoll->flagD9 = 0;
            screenshotPaperdoll->SetTextureHandle(sync310);
            screenshotPaperdoll->Setup();
            screenshotPaperdoll->p84->drawEnabled = 0;
            SetPaperdollSceneFlag8C(screenshotPaperdoll, true);
            screenshotPaperdoll->p80->SetClearColor(ClearColorInit(0.0f, 0.0f, 0.0f, 0.0f));
        }
        CCObject *o = paperCreature.Get();
        Graphics::IBaseObject *mo = (Graphics::IBaseObject *)o->CCObject::GetCurrentModel();
        GraphicsStructures::Object *model = static_cast<GraphicsStructures::Object *>(mo);
        CCCreature *o2 = paperCreature.Get();
        CAppearance *m = o2->appearance;
        m->morphRef.operator=(*(const Multithreading::SynchSafePointer<void> *)model->GetMorphSafePointer());
        screenshotPaperdoll->SetCreature(paperCreature.Get(), false, false, 0);
        {
            Multithreading::SynchSafePointer<void> bc2((void *)0);
            CCCreature *o3 = paperCreature.Get();
            GetCreatureAppearance(o3)->morphRef.operator=(bc2);
        }
        screenshotPaperdoll->p84->drawOnce = 1;
    }
}

// FUNCTION: 0x007C0480
void ForScript_PreloadCharGen()
{
    CharGen::PreloadRims();
    CharGen::WaitForRims();
    C2DASource *table = g_rules->gdaStore->FindTable(0x125);
    if (table == 0)
        return;
    GUI::GUIPaperdoll paperdoll(-1, -1);
    Multithreading::SynchSafePointer<void> morphs[6];
    for (int row = 0; row < table->vf14(); ++row)
    {
        int code;
        table->GetIntByIndices(row, 0, &code);
        if (code <= 0)
            continue;
        ECBase::ECString templateName;
        table->GetStringByIndices(row, 1, &templateName);
        CAppearance appearance;
        if (!CAppearance::LoadFromCreatureTemplate(&appearance, &templateName))
            continue;
        int race = code / 1000;
        int head = (code % 1000) / 100;
        int skin = code % 10;
        int type;
        switch (race)
        {
        case 1:
            type = 3;
            break;
        case 2:
            type = 2;
            break;
        default:
            type = 15;
            break;
        }
        for (int g = 0; g < 2; ++g)
        {
            CCCreature *creature = new CCCreature(-1, 0, 1);
            creature->SetTag(&g_paperCreatureTag);
            appearance.SetUnk54(race);
            appearance.SetGender((unsigned char)(2 - g));
            appearance.SetOriginalType(type);
            appearance.SizeFromAprBase(type);
            creature->SetRacialType(race);
            creature->SetGender((unsigned char)(2 - g));
            creature->movementController.SetAppearanceType(appearance.appearanceType, appearance.gender);
            creature->CreateAnimBase(appearance.GetModelKind(0));
            creature->SetUnavailableLevels(14);
            creature->SetModelLodLevel(0);
            creature->stats.Get()->SetBase(0x1b, (float)head, 0);
            creature->stats.Get()->SetBase(0x25, (float)skin, 0);
            int varKey[2] = {0, 11};
            creature->scriptVariables.ForScript_SetLocalInt((const ScriptVariableKey *)varKey, 1, 1, true);
            creature->SetAppearance(&appearance, 0, 0, 1);
            g_paperdollCreatures.push_back(creature);
            bool shared = (skin == 1 && race == 2) || (skin == 2 && race == 1);
            if (morphs[GUI::GUIPaperdoll::GetRaceGenderIndex(creature)].IsValid() && !shared)
            {
                SetAppearanceMorph(GetCreatureAppearance(creature),
                                   morphs[GUI::GUIPaperdoll::GetRaceGenderIndex(creature)]);
                creature->SetAppearance(GetCreatureAppearance(creature), 0, 0, 1);
            }
            else
            {
                int raceGender = GUI::GUIPaperdoll::GetRaceGenderIndex(creature);
                GUI::CharGenMorphConfig *config = GUI::CharGenMorphConfig::Get();
                ECBase::ECDynArray<ECBase::ECString> &presets = config->headPresets[raceGender];
                const ECBase::ECString &firstPreset = presets[0];
                ECBase::ECString preset(firstPreset);
                SetPaperCreature(paperdoll.paperCreature, creature);
                paperdoll.sourceCreature = creature;
                paperdoll.ResetMorphEditor();
                paperdoll.LoadHeadPresetByName(&preset);
                paperdoll.ReadSlidersFromRecipe();
                paperdoll.KeepNonSliderTargets();
                paperdoll.BuildAndApplyHeadMorph(1);
                SetPaperCreature(paperdoll.paperCreature, 0);
                paperdoll.sourceCreature = 0;
                if (creature->CCObject::GetCurrentModel() != 0 && !shared)
                {
                    void *m = creature->CCObject::GetCurrentModel();
                    GraphicsStructures::Object *model = m ? (GraphicsStructures::Object *)((char *)m - 8) : 0;
                    const Multithreading::SynchSafePointer<void> *morph =
                        (const Multithreading::SynchSafePointer<void> *)model->GetMorphSafePointer();
                    Multithreading::SynchSafePointer<void> &slot =
                        morphs[GUI::GUIPaperdoll::GetRaceGenderIndex(creature)];
                    slot = *morph;
                }
            }
            if (creature->CCObject::GetCurrentModel() != 0)
            {
                void *m = creature->CCObject::GetCurrentModel();
                GraphicsStructures::Object *model = m ? (GraphicsStructures::Object *)((char *)m - 8) : 0;
                ((Graphics::IBaseObject *)((char *)model + 8))->SetFlagBits(0x2000);
                g_paperdollHeadMorphByCreature.Insert(*(unsigned int *)&creature, *model->GetMorphSafePointer());
            }
        }
    }
}

namespace GUI
{
// FUNCTION: 0x007C0AC0
ComposeMorphTask::ComposeMorphTask(GraphicsStructures::Object **model,
                                   ECBase::ECDynArray<ECBase::ECString> *storedPartNames)
    : Multithreading::Task(1), morph(0), model(model), storedPartNames(storedPartNames), done(0, 0)
{
}

class __declspec(novtable) ComposeMorphTask;

// FUNCTION: 0x007C0B60
ComposeMorphTask::~ComposeMorphTask()
{
}

} // namespace GUI
// From src/GUI/0x007C0BF0_GUI_GUIPaperdoll_CommandCreateCreature_Execute.cpp
// FUNCTION: 0x007C0BF0
void GUI::GUIPaperdoll::CommandCreateCreature::Execute()
{
    CCCreature *currentSource = paperdoll->sourceCreature;
    if (source != currentSource || request != paperdoll->creatureRequestId)
    {
        if (busy)
        {
            if (!pendingCreature->GetAnimation()->HasAnyLodSlot())
                busy = false;
        }
        if (!busy)
        {
            if (pendingCreature)
                delete pendingCreature;
            pendingCreature = 0;
        }
        return;
    }
    if (busy)
    {
        if (pendingCreature->GetAnimation()->HasAnyLodSlot())
            return;
        Graphics::IBaseObject *m = PaperdollModel(pendingCreature);
        m->SetFlagBits(0x2000);
        SetPlaceXYZVal(m, Math::Vector4f(0.0f, 0.0f, 0.0f));
        m->SetOrientation(&paperdoll->creatureOrientation);
        pendingCreature->ForScript_SetSoundSet(&source->soundSetName, 0);
        pendingCreature->GetAnimation()->voiceAtListener = true;
        void *tree = pendingCreature->GetAnimation()->GetClipRootTreeName(1);
        if (tree)
            pendingCreature->GetAnimation()->SetBlendTreePriority(tree, 0);
        pendingCreature->Play(1, 1.0f, -1.0f, 1);
        GUIPaperdoll *oldPaperdoll = paperdoll;
        if (oldPaperdoll->paperCreature.Get())
        {
            if (!flagB && oldPaperdoll->paperCreature.Get()->GetAnimation())
            {
                int id = paperdoll->paperCreature.Get()->GetAnimation()->currentAnimId;
                int t = paperdoll->paperCreature.Get()->GetAnimation()->GetAnimationTimeById(id);
                pendingCreature->Play(id, 1.0f, -1.0f, 1);
                pendingCreature->GetAnimation()->SetAnimationTimeById(id, (float)(t * 0.0010000000474974513));
            }
            GUIPaperdoll *portraitPaperdoll = paperdoll;
            if (portraitPaperdoll->paperCreature.Get()->portraitRenderer)
            {
                void *src = (void *)portraitPaperdoll->paperCreature.Get()->portraitProperties.Get();
                ((PortraitSettings *)pendingCreature->portraitProperties.Get())->CopyFrom(src);
                pendingCreature->UpdatePortrait();
            }
            paperdoll->RemovePaperCreature();
        }
        paperdoll->paperCreature.Set(pendingCreature);
        paperdoll->flag6C = 1;
        paperdoll->paperCreature.Get()->ResetFade();
        GUIPaperdoll *pd = paperdoll;
        pd->paperCreature.Get()->AddToScene(pd->p84);
        paperdoll->paperCreature.Get()->SetShownInRoom(1);
        if (paperdoll->paperdollMode == 1)
        {
            Graphics::IBaseObject *m2 = PaperdollModel(paperdoll->paperCreature.Get());
            m2->SetPlaceXYZ(&paperdoll->creaturePosition.x);
            m2->SetOrientation(&paperdoll->creatureOrientation);
        }
        if (g_clientExoApp->gameModeController->GetGameMode() != 11)
        {
            paperdoll->UpdateCamera(0);
        }
        else
        {
            GUIPaperdoll *cameraPaperdoll = paperdoll;
            if (cameraPaperdoll->attr144.Get() == 1)
                cameraPaperdoll->UpdateCamera(1);
        }
        pendingCreature = 0;
        busy = false;
        paperdoll->UpdateCharGenScreenshot();
        AnimBase *a = paperdoll->sourceCreature->GetAnimation();
        AnimBase *b = paperdoll->paperCreature.Get()->GetAnimation();
        if (a && b)
        {
            Graphics::IBaseObject *px = a->modelLods->currentModel;
            GraphicsStructures::Object *x = (GraphicsStructures::Object *)(px ? (char *)px - 8 : 0);
            Graphics::IBaseObject *py = b->modelLods->currentModel;
            GraphicsStructures::Object *y = (GraphicsStructures::Object *)(py ? (char *)py - 8 : 0);
            GUI::CopyEquipmentToPaperCreature(x, y, paperdoll->paperCreature.Get());
        }
        else
        {
            ECBase::ECString name;
            if (pendingCreature)
                name = *(ECBase::ECString *)pendingCreature->GetNameText();
        }
    }
    else
    {
        pendingCreature = new CCCreature(-1, 0, 1);
        pendingCreature->movementController.SetAppearanceType(appearance.appearanceType, appearance.gender);
        pendingCreature->CreateAnimBase(appearance.GetModelKind(0));
        pendingCreature->SetTag(&g_paperCreatureTag);
        int key[2] = {0, 11};
        pendingCreature->scriptVariables.ForScript_SetLocalInt((const ScriptVariableKey *)key, 1, 1, true);
        pendingCreature->SetUnavailableLevels(14);
        pendingCreature->SetModelLodLevel(0);
        if (flagA)
        {
            appearance.morphRef = *(const Multithreading::SynchSafePointer<void> *)&s_pendingHeadMorph;
            s_pendingHeadMorph = 0;
        }
        pendingCreature->LoadAppearance((int)&appearance, 1, 0, 1);
        busy = true;
    }
}

// FUNCTION: 0x007C11D0
void GUI::GUIPaperdoll::CommandCreateMorph::Execute()
{
    void *v58 = paperdoll->sourceCreature;
    if (source == v58 && request == paperdoll->creatureRequestId)
    {
        if (busy != 0)
        {
            if (worker->status == 3)
            {
                GUIPaperdoll::s_pendingHeadMorph = owner->morph;
                owner->morph = 0;
                busy = 0;
            }
            return;
        }
        GUIPaperdoll::s_pendingHeadMorph = 0;
        if (paperdoll->morphSub2f8 != 0)
        {
            paperdoll->morphSub2f8->ClearMorph();
        }
        worker = new ECResMan::ReadRequest(0);
        owner = new GUI::ComposeMorphTask(&paperdoll->morphSub2f8, &paperdoll->morphSub2fc);
        paperdoll->flagD8 = 1;
        paperdoll->BuildMorphRecipe(&owner->headPreset);
        paperdoll->flagD8 = 0;
        owner->done.Reset();
        Multithreading::ThreadManager::Get()->QueueTask(owner, (Multithreading::Task *)worker);
        busy = 1;
        return;
    }
    else
    {
        if (busy != 0)
        {
            if (worker->status == 3)
            {
                busy = 0;
            }
            if (busy != 0)
                return;
        }
        GUIPaperdoll::s_pendingHeadMorph = 0;
    }
}

// From src/GUI/0x007C1390_GUI_GUIPaperdoll_CommandApplyMorph_Execute.cpp
// FUNCTION: 0x007C1390
void GUIPaperdoll::CommandApplyMorph::Execute()
{
    ECBase::ECString name(this->paperdoll->paperCreature.Get()->soundSetName);
    {
        CCCreature *a = this->paperdoll->paperCreature.Get();
        CAppearance *ap = a->appearance;
        ap->morphRef.operator=(*(const Multithreading::SynchSafePointer<void> *)&GUIPaperdoll::s_pendingHeadMorph);
    }
    GUIPaperdoll *pd = this->paperdoll;
    {
        CCCreature *a = pd->paperCreature.Get();
        pd->RefreshPaperCreature(a->appearance);
    }
    {
        Multithreading::SynchSafePointer<void> tmp(0);
        CCCreature *a = this->paperdoll->paperCreature.Get();
        CAppearance *ap = a->appearance;
        ap->morphRef.operator=(tmp);
    }
    this->paperdoll->paperCreature.Get()->ForScript_SetSoundSet(&name, 0);
    this->paperdoll->paperCreature.Get()->GetAnimation()->voiceAtListener = true;
    GUIPaperdoll::s_pendingHeadMorph = 0;
    GUIPaperdoll *pd2 = this->paperdoll;
    if (pd2->attr144.Get() == 1)
    {
        pd2->SetModelParts3And4Flag(false);
    }
    if (this->paperdoll->paperdollMode == 1)
    {
        void *obj = this->paperdoll->paperCreature.Get()->CCObject::GetCurrentModel();
        char *base = obj ? (char *)obj - 8 : 0;
        Graphics::IBaseObject *ip = (Graphics::IBaseObject *)(base + 8);
        ip->SetPlaceXYZ(&this->paperdoll->creaturePosition.x);
        ip->SetOrientation(&this->paperdoll->creatureOrientation);
    }
    if (this->paperdoll->morphApplyRequestId == this->request)
    {
        this->paperdoll->UpdateCharGenScreenshot();
    }
}

// FUNCTION: 0x007C55F0 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x007C5930 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::RemoveMember

// FUNCTION: 0x007C5960 SmartData::Attribute<CCCreature *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetMemberName
